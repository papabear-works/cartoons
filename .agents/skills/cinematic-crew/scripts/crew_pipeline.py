"""Cinematic Studio Crew orchestrator for Antigravity `run_workflow`.

Coordinates 9 specialized roles from story pitch to shipped 1080x1920 voiced MP4:
1. Story Architect (w/ upfront compliance_notes & virality_plan) -> 2. Parallel Pre-Pro
-> 3. Scene Build & Voice Render -> 4. Visual QA Critic -> 5. Critic Polish Loop
-> 6. Parallel Platform Compliance (08) & Virality/Algorithm Gate (09) -> 7. Release Producer.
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
    "required": ["title", "hook", "lesson", "compliance_notes", "virality_plan", "shots"],
    "properties": {
        "title": {"type": "string"},
        "hook": {"type": "string"},
        "lesson": {"type": "string"},
        "compliance_notes": {
            "type": "object",
            "required": [
                "audience",
                "disclosure_required",
                "ai_sensitive_topic_check",
                "series_originality_delta",
                "rights_plan",
            ],
            "properties": {
                "audience": {"type": "string"},
                "disclosure_required": {"type": "boolean"},
                "ai_sensitive_topic_check": {"type": "string"},
                "series_originality_delta": {"type": "string"},
                "rights_plan": {"type": "string"},
            },
        },
        "virality_plan": {
            "type": "object",
            "required": [
                "scroll_stop_hook",
                "curiosity_loop",
                "share_trigger",
                "rewatch_bridge",
                "target_title",
            ],
            "properties": {
                "scroll_stop_hook": {"type": "string"},
                "curiosity_loop": {"type": "string"},
                "share_trigger": {"type": "string"},
                "rewatch_bridge": {"type": "string"},
                "target_title": {"type": "string"},
            },
        },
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

COMPLIANCE_SCHEMA = {
    "type": "object",
    "required": [
        "approved",
        "youtube_audience",
        "ai_disclosure_youtube",
        "ai_label_meta",
        "issues",
        "upload_notes",
    ],
    "properties": {
        "approved": {"type": "boolean"},
        "youtube_audience": {"type": "string"},
        "ai_disclosure_youtube": {"type": "boolean"},
        "ai_label_meta": {"type": "boolean"},
        "issues": {"type": "array", "items": {"type": "string"}},
        "upload_notes": {"type": "string"},
    },
}

QA_SCHEMA = {
    "type": "object",
    "required": ["passed", "g14_passed", "gates", "fixes"],
    "properties": {
        "passed": {"type": "boolean"},
        "g14_passed": {"type": "boolean"},
        "gates": {"type": "object"},
        "fixes": {"type": "array", "items": {"type": "string"}},
    },
}

VIRALITY_SCHEMA = {
    "type": "object",
    "required": ["score", "pass", "breakdown", "title", "cover_time_s", "hashtags", "upgrades"],
    "properties": {
        "score": {"type": "number"},
        "pass": {"type": "boolean"},
        "breakdown": {"type": "object"},
        "title": {"type": "string"},
        "cover_time_s": {"type": "number"},
        "hashtags": {"type": "array", "items": {"type": "string"}},
        "upgrades": {"type": "array", "items": {"type": "string"}},
    },
}

STR_SCHEMA = {"type": "string"}


async def run():
    log(f"Starting Cinematic Crew ({mode}) for film '{film}'")

    if mode == "audit":
        phase("Audit Fan-Out (Non-Destructive Specialists)")
        dp_ref = (SKILL_DIR / "02_dp_lighting.md").read_text(encoding="utf-8")
        set_ref = (SKILL_DIR / "03_set_prop_designer.md").read_text(encoding="utf-8")
        anim_ref = (SKILL_DIR / "04_character_animator.md").read_text(encoding="utf-8")
        voice_ref = (SKILL_DIR / "05_voice_sound.md").read_text(encoding="utf-8")
        qa_ref = (SKILL_DIR / "06_qa_critic.md").read_text(encoding="utf-8")
        comp_ref = (SKILL_DIR / "08_platform_compliance.md").read_text(encoding="utf-8")
        vir_ref = (SKILL_DIR / "09_growth_virality.md").read_text(encoding="utf-8")

        g14_ref = (SKILL_DIR / "10_story_literal_g14.md").read_text(encoding="utf-8")
        qa_sheet = f"{ROOT_DIR.as_posix()}/films/{film}/out/{film}/qa/qa_sheet.jpg"
        audit_items = [
            ("DP & Lighting Audit", STR_SCHEMA, f"{dp_ref}\n\nAudit camera, lighting ratios, Kelvin contrast, 180/30 rules, and 810x940 safe zones for '{SCENE_CPP}' and '{qa_sheet}'. Brief: {brief}"),
            ("Set & Prop Audit", STR_SCHEMA, f"{set_ref}\n\nAudit FG/MG/BG depth, value hierarchy, tangents, and prop contact heights for '{SCENE_CPP}' and '{qa_sheet}'. Brief: {brief}"),
            ("2.5D Animator Audit", STR_SCHEMA, f"{anim_ref}\n\nAudit walk phases, near/far arm/leg order, elbows, shoulders, silhouettes, and lipsync for '{SCENE_CPP}' and '{qa_sheet}'. Brief: {brief}"),
            ("Voice & Sound Audit", STR_SCHEMA, f"{voice_ref}\n\nAudit '{film}_voice.txt' parameters, LUFS/dBTP targets, phrasing, and overrun risks in '{ROOT_DIR.as_posix()}/films/{film}/'. Brief: {brief}"),
            ("QA Critic & G14 Audit", QA_SCHEMA, f"{qa_ref}\n\n{g14_ref}\n\nInspect '{qa_sheet}' (plus cue stills if available) via read_file across all 6 engine QA gates AND Gate G14 story-literal staging. Brief: {brief}"),
            ("Platform Compliance Audit", COMPLIANCE_SCHEMA, f"{comp_ref}\n\nAudit '{SCENE_CPP}', '{film}_timing.txt', '{film}_voice.txt', and '{qa_sheet}' against YouTube YPP/Shorts & Meta Content Monetization. Brief: {brief}"),
            ("Virality & Algorithm Audit", VIRALITY_SCHEMA, f"{vir_ref}\n\nScore '{SCENE_CPP}', '{film}_timing.txt', '{film}_voice.txt', and '{qa_sheet}' on the 100-pt rubric. Brief: {brief}"),
        ]
        results = await parallel(
            audit_items,
            lambda item: agent(role=item[0], model="inherit", schema=item[1], prompt=item[2]),
        )
        dp_a, set_a, anim_a, voice_a, qa_a, comp_a, vir_a = results
        log("Audit complete | QA passed:", qa_a["passed"], "| Compliance:", comp_a["approved"], "| Virality:", f"{vir_a['score']}/100")
        return {
            "film": film,
            "mode": "audit",
            "dp": dp_a,
            "set_props": set_a,
            "animation": anim_a,
            "voice": voice_a,
            "qa": qa_a,
            "compliance": comp_a,
            "virality": vir_a,
        }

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
            "Rules: use But/Therefore causality; captions <= 23 chars; film >= 10 s for Meta Reels; shot lines under 16 words so TTS finishes inside each shot; include upfront compliance_notes (COPPA, originality delta, disclosure, rights) AND virality_plan (0-1.5s hook, curiosity loop, DM-share trigger, rewatch bridge, title)."
        ),
    )
    log("Story locked:", story_plan["title"], "| shots:", len(story_plan["shots"]))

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

    phase("3. Author Scene, Timing, Voice & Gate G14 Story Cues")
    g14_ref = (SKILL_DIR / "10_story_literal_g14.md").read_text(encoding="utf-8")
    build_summary = await agent(
        role="Lead Scene Assembler",
        model="inherit",
        schema=STR_SCHEMA,
        prompt=(
            f"Write or update '{SCENE_CPP}', '{film}_timing.txt', '{film}_voice.txt', and '{film}_story_cues.md' "
            f"(plus companion _rigs/_env/_cast wrappers if needed) cleanly synthesizing:\n"
            f"- Story: {story_plan}\n"
            f"- DP/Light: {dp_spec}\n"
            f"- Set/Props: {set_spec}\n"
            f"- Animation: {anim_spec}\n"
            f"- Voice: {voice_spec}\n"
            f"- Gate G14 Rule:\n{g14_ref}\n\n"
            "Then run `short.py voice` to generate `out/" + film + "/" + film + "_voice.json`, backfill exact timestamps into `" + film + "_story_cues.md`, "
            "run `short.py qa \"" + SCENE_CPP + "\"` plus cue-timestamp `--full` stills, and return the qa_sheet + cue still paths."
        ),
    )
    log("Scene assembled:", build_summary)

    phase("4. QA & Continuity Critic (incl. Hard Stop Gate G14)")
    qa_ref = (SKILL_DIR / "06_qa_critic.md").read_text(encoding="utf-8")
    critic = agent(role="QA Critic", model="inherit", schema=QA_SCHEMA)
    qa_report = await critic(
        f"{qa_ref}\n\n{g14_ref}\n\nInspect out/{film}/qa/qa_sheet.jpg, `{film}_story_cues.md`, and cue-timestamp stills for '{SCENE_CPP}' via read_file across all 6 engine QA gates AND Gate G14.",
        QA_SCHEMA,
    )

    if not qa_report["passed"] or not qa_report["g14_passed"]:
        phase("5. Critic & Gate G14 Polish Loop")
        log("QA/G14 requested fixes:", qa_report["fixes"])
        await agent(
            role="Polish Fixer",
            model="inherit",
            schema=STR_SCHEMA,
            prompt=(
                f"Fix every QA and Gate G14 failure listed below in '{SCENE_CPP}' (or timing/voice/story_cues), then rerun `short.py qa` and cue stills:\n"
                f"{qa_report['fixes']}"
            ),
        )
        qa_report = await critic(
            f"Re-inspect updated out/{film}/qa/qa_sheet.jpg and cue stills; confirm passed=true AND g14_passed=true.",
            QA_SCHEMA,
        )
        if not qa_report["passed"] or not qa_report["g14_passed"]:
            raise RuntimeError(f"QA Critic / Gate G14 blocked release: {qa_report['fixes']}")

    phase("6. Platform Compliance & Virality Gates (Parallel)")
    comp_ref = (SKILL_DIR / "08_platform_compliance.md").read_text(encoding="utf-8")
    vir_ref = (SKILL_DIR / "09_growth_virality.md").read_text(encoding="utf-8")

    gates = await parallel(
        [
            (
                "Platform Compliance Officer",
                COMPLIANCE_SCHEMA,
                (
                    f"{comp_ref}\n\n"
                    f"Audit '{SCENE_CPP}', '{film}_timing.txt', '{film}_voice.txt', and out/{film}/qa/qa_sheet.jpg "
                    f"against YouTube YPP/Shorts and Meta/Facebook Content Monetization rules.\n"
                    f"Upfront compliance_notes: {story_plan.get('compliance_notes', story_plan)}"
                ),
            ),
            (
                "Virality & Algorithm Strategist",
                VIRALITY_SCHEMA,
                (
                    f"{vir_ref}\n\n"
                    f"Score '{SCENE_CPP}', '{film}_timing.txt', '{film}_voice.txt', and out/{film}/qa/qa_sheet.jpg "
                    f"on the 100-pt virality rubric (pass >= 75).\n"
                    f"Upfront virality_plan: {story_plan.get('virality_plan', story_plan)}"
                ),
            ),
        ],
        lambda item: agent(role=item[0], model="inherit", schema=item[1], prompt=item[2]),
    )
    compliance, virality = gates
    if not compliance["approved"]:
        raise RuntimeError(f"Platform Compliance blocked release: {compliance['issues']}")
    if not virality["pass"]:
        raise RuntimeError(f"Virality Strategist held release ({virality['score']}/100): {virality['upgrades']}")
    log(
        "Compliance approved:", compliance["youtube_audience"],
        "| YT AI label:", compliance["ai_disclosure_youtube"],
        "| Meta AI label:", compliance["ai_label_meta"],
        "| Virality score:", f"{virality['score']}/100",
    )

    phase("7. Release Producer")
    rel_ref = (SKILL_DIR / "07_release_producer.md").read_text(encoding="utf-8")
    shipped = await agent(
        role="Release Producer",
        model="inherit",
        schema=STR_SCHEMA,
        prompt=(
            f"{rel_ref}\n\nRender Full HD voiced film with `python \"X:/Cartoons/scripts/short.py\" film \"{SCENE_CPP}\" --voice auto`, "
            "verify zero voice overruns, run studio CI checks, include upload disclosure + packaging notes "
            f"(compliance={compliance}, virality={virality}), and prepare/merge branch cleanly into main."
        ),
    )
    log("Shipped:", shipped)
    return {
        "film": film,
        "qa_passed": qa_report["passed"],
        "compliance": compliance,
        "virality": virality,
        "release": shipped,
    }


await run()
