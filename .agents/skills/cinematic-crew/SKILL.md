---
name: cinematic-crew
description: >-
  MANDATORY studio pipeline for ALL cartoon, film, rig, environment, voice, and QA
  tasks in Cartoons/CartoonsStudio. Automatically orchestrates 7 expert roles
  (Story Architect, DP/Lighting, Set & Prop Designer, 2.5D Character Animator,
  Voice/Sound Director, QA Critic, and Release Producer) from story pitch to
  QA-verified 1080x1920 voiced MP4s and merged CI/CD releases. Activate proactively
  on every creative, debugging, audit, or production request.
---

# Cinematic Production Crew (`cinematic-crew`)

A 7-specialist production studio wired directly into `X:\CartoonsStudio` so every Short feels deliberately directed, warmly lit, grounded in 3D space, cleanly voiced, and shipped through CI/CD.

## The Crew (Story → Ship)

| Phase | Specialist | Department Brief | Owns |
|---|---|---|---|
| 1. Story | **Story Architect** | [01_story_architect.md](./references/01_story_architect.md) | 1-sentence hook, emotional turn, shot beat sheet, <= 23 char captions |
| 2. Visual Pre-Pro | **DP & Lighting Director** | [02_dp_lighting.md](./references/02_dp_lighting.md) | Lenses (`fov`), shot ladder, `creep`, 180° screen direction, motivated key/fill lamps |
| 2. Visual Pre-Pro | **Set & Prop Designer** | [03_set_prop_designer.md](./references/03_set_prop_designer.md) | `town_env.h` world/room layout, surface heights (`0.15`/`0.42`/`0.56`/`0.616`/`0.80`), prop grounding |
| 3. Performance | **2.5D Character Animator** | [04_character_animator.md](./references/04_character_animator.md) | `custom_rig.h`/`series_cast.h` casting, `RigKey` beats, lipsync, near/far 3/4 walk kinematics |
| 4. Audio | **Voice & Sound Director** | [05_voice_sound.md](./references/05_voice_sound.md) | `_voice.txt` (`ref=`, `temp=0.58..0.64`, `exag`/`cfg` arc), Chatterbox TTS + FFmpeg leveling |
| 5. Quality Gate | **QA & Continuity Critic** | [06_qa_critic.md](./references/06_qa_critic.md) | `SHORT qa` (`qa_sheet.jpg`) visual audit across all 6 gates (`3D`, `Science`, `Space`, `Edges`, `Grip`, `Story`) |
| 6. Ship | **Release Producer** | [07_release_producer.md](./references/07_release_producer.md) | `SHORT film --voice auto`, stream check, docs, CI checks, `--no-ff` merge to `main` |

## Execution Modes

### Mode A: Autonomous Crew Workflow (`run_workflow`)
Run [scripts/crew_pipeline.py](./scripts/crew_pipeline.py) with `run_workflow`:

```text
run_workflow(
  ScriptPath="X:/CartoonsStudio/.agents/skills/cinematic-crew/scripts/crew_pipeline.py",
  Args={"film": "<stem>", "brief": "<story or goal>", "mode": "produce"},
  Description="Produce <stem> with the 7-role Cinematic Crew"
)
```

Supported `mode` values in [scripts/workflow.json](./scripts/workflow.json):
- `"produce"` (default): Full Story → Parallel Visual Pre-Pro → Scene/Voice Authoring → `SHORT qa` + Critic Loop → `SHORT film --voice auto` + Release check.
- `"audit"`: Parallel DP/Lighting + Animator + Voice + QA Critic audit on an existing film in `films/<film>/`, outputting prioritized surgical fixes before re-render.

### Mode B: Manual / Subagent Relay
When making targeted edits without `run_workflow`:
1. Invoke the relevant specialist role prompt from `references/` via `invoke_subagent` (parallelizing Phase 2 DP + Set + Animator).
2. Always run `python "X:/Cartoons/scripts/short.py" qa "X:/CartoonsStudio/films/<film>/<film>.cpp"` and inspect `out/<film>/qa/qa_sheet.jpg` via `read_file` before running `film --voice auto`.
3. Never merge to `main` until CI validation (`.github/workflows/ci.yml`) passes locally.
