---
trigger: always_on
description: Mandatory auto-trigger rules for CartoonsStudio films, modular rigs, voice scripts, and the 7-role Cinematic Production Crew.
---

# CartoonsStudio Production Rules (Auto-Trigger Crew)

When creating, revising, fixing, auditing, or shipping ANY film, series, rig, environment, or voice track in `X:\CartoonsStudio`:

1. **MANDATORY — Auto-Trigger `cinematic-crew`:** Always load `.agents/skills/cinematic-crew/SKILL.md` first and run every task through the **9 experts** (`01 Story Architect + upfront compliance & virality plan` -> `02 DP & Lighting` -> `03 Set & Prop` -> `04 2.5D Animator` -> `05 Voice & Sound` -> `06 QA Critic` -> `08 Platform Compliance` + `09 Virality & Algorithm` -> `07 Release Producer`). For multi-step builds or audits, run `scripts/crew_pipeline.py` via `run_workflow`.
2. **Never edit `X:\Cartoons\engine/`**. All custom rigs, cast presets, environments, and helpers live in `X:\CartoonsStudio\`.
3. **Visual & Audio Invariants (must hold before shipping):**
   - **Captions:** Keep `f.captions` <= 23 chars in the clear `62–78%` band; keep foreground props clear of caption height.
   - **Lighting:** Warm front fill inside `"roomNight"` scenes (`~1.1–1.3` intensity); never leave characters dark blue or washed out.
   - **2.5D Walk Depth:** When walking left → right (`strideDirX > 0`), near arm/leg (`L`) layer in front of the torso with backward-bending elbows and near leg consistently forward of far leg (`R`); reverse when walking right → left.
   - **Gate G14 (Story-Literal Visual Staging):** Every concrete spoken character, prop, verb, and before→after state must exist in 3D and animate within `±0.5 s` of its locked `out/<stem>/<stem>_voice.json` cue (logged in `<stem>_story_cues.md`, checked via `--full` cue stills; see `references/10_story_literal_g14.md`).
   - **QA Before Film:** Always run `short.py qa <scene>.cpp` and inspect `qa_sheet.jpg` across all 6 gates (`3D`, `Science`, `Space`, `Edges`, `Grip`, `Story`) plus Gate G14 before rendering `--voice auto`.
   - **Branch & CI Flow:** Work on `feat/*`, `proj/*`, or `fix/*`, verify CI checks (`.github/workflows/ci.yml`), push, and merge `--no-ff` into `main`.
