"""Cinematic Studio Crew orchestrator for Antigravity `run_workflow`.

Coordinates 7 specialized roles from story pitch to shipped 1080x1920 voiced MP4:
1. Story Architect -> 2. Parallel Pre-Pro (DP + Set + Animator + Voice)
-> 3. Scene Build & Voice Render -> 4. Visual QA Critic -> 5. Ship/Release.
"""

from pathlib import Path

film = args["film"]
brief = args["brief"]
mode = args.get("mode", "produce")

_candidates = [Path(w) for w in WORKSPACES] + [Path("X:/CartoonsStudio"), Path(".")]
ROOT_DIR = next(
    (c for c in _candidates if (c / ".cartoonstudio").exists()),
    Path("X:/CartoonsStudio") if Path("X:/CartoonsStudio").exists() else Path("."),
)
SKILL_DIR = ROOT_DIR / ".agents" / "skills" / "cinematic-crew" / "references"
SCENE_CPP = f"{ROOT_DIR.as_posix()}/films/{film}/{film}.cpp"

STORY_SCHEMA = {
    "type": "object",
    "required": ["title", "hook", "lesson", "shots"],
    "properties": {
        "title": {"type": "string"},
        "hook": {"type": "string"},
        "lesson": {"type": "string"},
        "shots": {
            "type": "array",
            "items": {
                "type": "object",
                "required": ["name", "seconds", "action", "caption", "dialogue", "emotion"],
                "properties": {
                    "name": {"type": "string"},
                    "seconds": {"type": "number"},
                    "action": {"type": "string"},
                    "caption": {"type": "string"},
                    "dialogue": {"type": "string"},
                    "emotion": {"type": "string"},
                },
            },
        },
    },
}

QA_SCHEMA = {
    "type": "object",
    "required": ["passed", "gates", "fixes"],
    "properties": {
        "passed": {"type": "boolean"},
        "gates": {"type": "object"},
        "fixes": {"type": "array", "items": {"type": "string"}},
    },
}

STR_SCHEMA = {"type": "string"}


async def run():
    log(f"Starting Cinematic Crew ({mode}) for film '{film}'")

    if mode == "produce":
        phase("1. Story Architect")
        story_ref = (SKILL_DIR / "01_story_architect.md").read_text(encoding="utf-8")
        story_plan = await agent(
            role="Story Architect",
            model="inherit",
            schema=STORY_SCHEMA,
            prompt=(
                f"{story_ref}\n\n"
                f"Create the shot-by-shot story blueprint for film '{film}'.\n"
                f"Brief: {brief}\n"
                "Rules: captions <= 23 chars; shot lines under 16 words so TTS finishes inside each shot."
            ),
        )
        log("Story locked:", story_plan["title"], "| shots:", len(story_plan["shots"]))
    else:
        story_plan = {"title": film, "brief": brief, "mode": "audit"}

    phase("2. Pre-Production Specialists (Parallel)")
    dp_ref = (SKILL_DIR / "02_dp_lighting.md").read_text(encoding="utf-8")
    set_ref = (SKILL_DIR / "03_set_prop_designer.md").read_text(encoding="utf-8")
    anim_ref = (SKILL_DIR / "04_character_animator.md").read_text(encoding="utf-8")
    voice_ref = (SKILL_DIR / "05_voice_sound.md").read_text(encoding="utf-8")

    dept_prompts = [
        ("DP & Lighting", f"{dp_ref}\n\nDesign camera & lighting plan for '{film}'. Input: {story_plan}"),
        ("Set & Prop Designer", f"{set_ref}\n\nDesign grounded sets & props for '{film}'. Input: {story_plan}"),
        ("2.5D Animator", f"{anim_ref}\n\nDesign cast rigs, walk layers, elbows & key beats for '{film}'. Input: {story_plan}"),
        ("Voice & Sound Director", f"{voice_ref}\n\nDesign _voice.txt casting/exag/cfg/temp script for '{film}'. Input: {story_plan}"),
    ]

    dept_specs = await parallel(
        dept_prompts,
        lambda item: agent(role=item[0], model="flash", schema=STR_SCHEMA, prompt=item[1]),
    )
    dp_spec, set_spec, anim_spec, voice_spec = dept_specs
    log("Pre-pro specs received from all 4 departments.")

    phase("3. Author Scene, Timing & Voice Files")
    build_summary = await agent(
        role="Lead Scene Assembler",
        model="inherit",
        schema=STR_SCHEMA,
        prompt=(
            f"Write or update '{SCENE_CPP}', '{film}_timing.txt', and '{film}_voice.txt' "
            f"(plus companion _rigs/_env/_cast wrappers if needed) cleanly synthesizing:\n"
            f"- Story: {story_plan}\n"
            f"- DP/Light: {dp_spec}\n"
            f"- Set/Props: {set_spec}\n"
            f"- Animation: {anim_spec}\n"
            f"- Voice: {voice_spec}\n\n"
            "Then run `python \"X:/Cartoons/scripts/short.py\" qa \"" + SCENE_CPP + "\"` and return the qa_sheet path."
        ),
    )
    log("Scene assembled:", build_summary)

    phase("4. QA & Continuity Critic")
    qa_ref = (SKILL_DIR / "06_qa_critic.md").read_text(encoding="utf-8")
    critic = agent(role="QA Critic", model="inherit", schema=QA_SCHEMA)
    qa_report = await critic(
        f"{qa_ref}\n\nInspect out/{film}/qa/qa_sheet.jpg for '{SCENE_CPP}' via read_file across all 6 gates.",
        QA_SCHEMA,
    )

    if not qa_report["passed"]:
        phase("5. Critic Polish Loop")
        log("QA requested fixes:", qa_report["fixes"])
        await agent(
            role="Polish Fixer",
            model="inherit",
            schema=STR_SCHEMA,
            prompt=(
                f"Fix every QA failure listed below in '{SCENE_CPP}' (or timing/voice), then rerun `short.py qa`:\n"
                f"{qa_report['fixes']}"
            ),
        )
        qa_report = await critic(
            f"Re-inspect updated out/{film}/qa/qa_sheet.jpg and confirm all 6 gates pass.",
            QA_SCHEMA,
        )
        if not qa_report["passed"]:
            raise RuntimeError(f"QA Critic blocked release: {qa_report['fixes']}")

    phase("6. Release Producer")
    rel_ref = (SKILL_DIR / "07_release_producer.md").read_text(encoding="utf-8")
    shipped = await agent(
        role="Release Producer",
        model="inherit",
        schema=STR_SCHEMA,
        prompt=(
            f"{rel_ref}\n\nRender Full HD voiced film with `python \"X:/Cartoons/scripts/short.py\" film \"{SCENE_CPP}\" --voice auto`, "
            "verify zero voice overruns, run studio CI checks, and prepare/merge branch cleanly into main."
        ),
    )
    log("Shipped:", shipped)
    return {"film": film, "qa_passed": qa_report["passed"], "release": shipped}


await run()
