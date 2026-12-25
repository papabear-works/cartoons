---
name: cinematic-crew
description: >-
  MANDATORY studio pipeline for ALL cartoon, film, rig, environment, voice, QA,
  platform-compliance, and virality tasks in Cartoons/CartoonsStudio. Automatically
  orchestrates 9 expert roles (Story Architect w/ upfront TOS & retention plan,
  DP/Lighting, Set & Prop Designer, 2.5D Character Animator, Voice/Sound Director,
  QA Critic, Platform Compliance & Monetization Officer, Virality & Algorithm
  Strategist, and Release Producer) from story pitch to QA-verified,
  monetization-checked, virality-scored 1080x1920 voiced MP4s and merged CI/CD
  releases. Activate proactively on every creative, debugging, audit, or
  production request.
---

# Cinematic Production Crew (`cinematic-crew`)

A **9-specialist** production studio wired directly into `X:\CartoonsStudio` so every Short feels deliberately directed, warmly lit, grounded in 3D space, cleanly voiced, compliant with **YouTube Shorts / YPP** & **Facebook (Meta) Content Monetization**, scored for **virality & retention**, and shipped through CI/CD.

## The Crew (Story → QA → Compliance & Virality → Ship)

| Phase | Specialist | Department Brief | Owns |
|---|---|---|---|
| 1. Story & Plan | **Story Architect** | [01_story_architect.md](./references/01_story_architect.md) | 1st-second hook, curiosity loop, emotional turn, shot beat sheet, `<= 23` char captions, **upfront `compliance_notes` + `virality_plan`** |
| 2. Visual Pre-Pro | **DP & Lighting Director** | [02_dp_lighting.md](./references/02_dp_lighting.md) | Lenses (`fov`), shot ladder, `creep`, 180° screen direction, motivated key/fill lamps |
| 2. Visual Pre-Pro | **Set & Prop Designer** | [03_set_prop_designer.md](./references/03_set_prop_designer.md) | `town_env.h` world/room layout, surface heights (`0.15`/`0.42`/`0.56`/`0.616`/`0.80`), prop grounding |
| 3. Performance | **2.5D Character Animator** | [04_character_animator.md](./references/04_character_animator.md) | `custom_rig.h`/`series_cast.h` casting, `RigKey` beats, lipsync, near/far 3/4 walk kinematics |
| 4. Audio | **Voice & Sound Director** | [05_voice_sound.md](./references/05_voice_sound.md) | `_voice.txt` (`ref=`, `temp=0.58..0.64`, `exag`/`cfg` arc), Chatterbox TTS + FFmpeg leveling |
| 5. Quality Gate | **QA & Continuity Critic** | [06_qa_critic.md](./references/06_qa_critic.md) | `SHORT qa` (`qa_sheet.jpg`) visual audit across all 6 gates (`3D`, `Science`, `Space`, `Edges`, `Grip`, `Story`) |
| 6. TOS & Monetization | **Platform Compliance Officer** | [08_platform_compliance.md](./references/08_platform_compliance.md) | Final YouTube YPP ("inauthentic content", synthetic disclosure, COPPA), Meta Reels (`>=10s`, "AI Info", unoriginality), voice/music/license rights |
| 6. Growth & Algo | **Virality & Algorithm Strategist** | [09_growth_virality.md](./references/09_growth_virality.md) | 100-pt virality scorecard (`>= 75` pass), Viewed-vs-Swiped-Away hook, loop mechanics, Meta Sends/Saves, title/cover/hashtags |
| 7. Ship | **Release Producer** | [07_release_producer.md](./references/07_release_producer.md) | `SHORT film --voice auto`, stream check, docs, CI checks, `--no-ff` merge to `main` |

> **Two-Gate Strategy:** Both **Compliance** and **Virality/Retention** run upfront in `01 Story Architect` (preventing wasted renders) **and** in parallel pre-publish gates (`08` + `09`) before `07 Release Producer` ships.
> **Hard Stop — Gate G14 (Story-Literal Visual Staging):** See [10_story_literal_g14.md](./references/10_story_literal_g14.md) and [story_cues_template.md](./resources/story_cues_template.md). Every concrete spoken character, prop, action verb, and before→after state in `<stem>_voice.txt` must exist in 3D and animate within `±0.5 s` of its locked `out/<stem>/<stem>_voice.json` cue (verified via `--full` cue stills in `06 QA Critic`).

## Execution Modes

### Mode A: Autonomous Crew Workflow (`run_workflow`)
Run [scripts/crew_pipeline.py](./scripts/crew_pipeline.py) with `run_workflow`:

```text
run_workflow(
  ScriptPath="X:/CartoonsStudio/.agents/skills/cinematic-crew/scripts/crew_pipeline.py",
  Args={"film": "<stem>", "brief": "<story or goal>", "mode": "produce"},
  Description="Produce <stem> with the 9-role Cinematic Crew"
)
```

Supported `mode` values in [scripts/workflow.json](./scripts/workflow.json):
- `"produce"` (default): Story + upfront `compliance_notes`/`virality_plan` → Parallel Visual Pre-Pro → Scene/Voice Authoring → `SHORT qa` + Critic Loop → Parallel Compliance (`08`) & Virality (`09`) Gates → `SHORT film --voice auto` + Release check.
- `"audit"`: Parallel DP/Lighting + Animator + Voice + QA Critic + Compliance + Virality audit on an existing film in `films/<film>/`, outputting prioritized surgical fixes before re-render.

### Mode B: Manual / Subagent Relay
When making targeted edits without `run_workflow`:
1. Invoke the relevant specialist role prompt from `references/` via `invoke_subagent` (always include `01` compliance/retention notes on new stories and `08` + `09` before publishing).
2. Always run `python "X:/Cartoons/scripts/short.py" qa "X:/CartoonsStudio/films/<film>/<film>.cpp"` and inspect `out/<film>/qa/qa_sheet.jpg` via `read_file` before running `film --voice auto`.
3. Never merge to `main` until CI validation (`.github/workflows/ci.yml`) passes locally.
