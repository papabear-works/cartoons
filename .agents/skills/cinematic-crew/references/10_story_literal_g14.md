# 10 — Story-Literal Visual Staging Rule (Gate G14)

Workspace-native specification for **`X:\CartoonsStudio`** (C++20 / OpenGL 4.1 `cartoon-shorts` engine) and **`cinematic-crew`**.

## Core Principle
Every concrete **character, group, prop, before/after state, and physical action verb** spoken in `<stem>_voice.txt` **MUST** be literally shown and animated on-screen inside the C++20 3D scene (`<stem>.cpp`) at the exact timestamp it is spoken (`±0.5 s`).

Never treat shots as scenic wallpaper or static idle loops while voiceover describes specific people, objects, or actions. Whenever a spoken line mentions something missing from `town_env.h`, `custom_rig.h`, or `series_cast.h`, **fabricate and add it** outside `X:\Cartoons\engine/` rather than omitting it or substituting a generic camera pan.

---

## Workspace Mapping (Generic 3D Pipeline → CartoonsStudio)

| Generic Concept | CartoonsStudio Equivalent |
|---|---|
| `Three.js / R3F` scene | C++20 `rk::World`, `rk::Node`, `studio::rig::ModularActor`, `studio::env::*`, `studio::cast::*` |
| Stateless `renderAt(t)` | Shot functions returning `std::shared_ptr<World>` with `RigKey` timelines & pure-time `w->tick(...)` (zero counters/state across frames) |
| `story-bible.md` | `films/<stem>/<stem>_story_cues.md` (template: [story_cues_template.md](../resources/story_cues_template.md)) |
| `prefabs-manifest.json` | Reusable studio headers: `rigs/series_cast.{h,cpp}`, `rigs/custom_rig.{h,cpp}`, `environments/town_env.{h,cpp}` |
| `word-timings.json` | `out/<stem>/<stem>_voice.json` emitted by `short.py voice <stem>.cpp` (exact `start`/`end` per line) |
| Look-dev cue keyframes | `short.py stills <stem>.cpp shot:t1,shot:t2 --full` inspected via `read_file` |
| Engine boundary | **Never edit `X:\Cartoons\engine/`** — add new props, cast presets, or sets inside `X:\CartoonsStudio\` |

---

## The 4 Mandatory Pillars

1. **Literal Entities (Characters, Groups & Props):**
   Every named person, crowd, or concrete object spoken aloud (e.g., two cups, torn lunch bag, dinner voucher, carved wooden sparrow, doctor's medical tote, six cups on a bench) must physically exist in the 3D scene and stay clearly framed when mentioned — never left off-screen or implied only by audio.
2. **Literal Actions & Movements (Spoken Verbs → `RigKey` / `w->tick(t)` Blocking):**
   Every spoken action verb must drive a matching deterministic animation within **`±0.5 s`** of its locked acoustic cue (e.g., *"walks up the hill"* → `walk = true` translation; *"hands are trembling"* → `w->tick` micro-tremor or `wince` + prop drop; *"pours two warm cups"* → arm reach / cup set onto table; *"waits under the lamppost"* → actors visibly framed under the practical lamp).
3. **Literal Before → After State Contrast:**
   When narration describes a negation, problem, or transformation (e.g., *"empty bench"* → *"six warm cups"*, *"cracked sparrow"* → *"mended"*, *"sad"* → *"smiling together"*), the scene must hold the true **"before"** state until the turning-point timestamp and transition visibly on cue. **Never spoil the "after" state early.**
4. **Proactive Content Addition:**
   If a spoken line introduces a prop, cast preset, expression, or motion missing from `town_env.h` / `series_cast.h`, build and stage it in `X:\CartoonsStudio\rigs\series_cast.{h,cpp}` (or sibling `<stem>_props.cpp`) during Stage 3 rather than omitting it.

---

## Workflow Integration Across the Crew

| Stage | Crew Role(s) | Action Trigger | Concrete Output Required |
|---|---|---|---|
| **1 · Story & Cue Lock** | `01 Story Architect` | Script creation | Write `films/<stem>/<stem>_story_cues.md` extracting every spoken noun, state contrast & verb; list missing cast/props to fabricate |
| **2 · Audio Timestamp Lock** | `05 Voice & Sound` | After `short.py voice <stem>.cpp` | Read `out/<stem>/<stem>_voice.json` and backfill exact `start–end` timestamps (`±0.25 s`) into `<stem>_story_cues.md` |
| **3 · Stateless 3D Stage Build** | `03 Set & Prop` + `04 2.5D Animator` | Scene build | Add missing props/cast outside `engine/`; bind every literal action & before→after transition via `RigKey` / pure-time `w->tick(...)` within `±0.5 s` of locked cue |
| **4 · Look-Dev Framing Check** | `02 DP & Lighting` | Pre-render polish | Run `short.py stills <stem>.cpp <cue_times> --full` and verify props/faces/actions sit grounded inside the `810 x 940` safe box |
| **5 · Gate G14 QA (Hard Stop)** | `06 QA Critic` | Before `SHORT film` | **Automated:** Confirm `<stem>_story_cues.md` has locked timestamps & zero missing props. **Visual:** Inspect `qa_sheet.jpg` + cue `stills` via `read_file` confirming 1:1 narration-to-visual match |

---

## Pass / Fail Gate Checklist (Gate G14)

- **FAIL (Hard Stop — block `SHORT film` & `main` merge):**
  - Generic scenic camera pans or idle breathing while voiceover describes concrete objects or actions.
  - Any spoken prop or named character omitted from the 3D scene.
  - "After" state visible before the spoken turning point (e.g., mended prop shown during *"cracked"*, full cups shown during *"empty"*).
  - Physical actions drifting more than **`±0.5 s`** off the locked `out/<stem>/<stem>_voice.json` cue.
- **PASS (Ready for Compliance/Virality & Release):**
  - Every concrete spoken entity exists in 3D, rests at verified contact height (`0.15`/`0.42`/`0.56`/`0.616`/`0.80`), and reads clearly on cue.
  - Every spoken verb drives a deterministic, timestamp-locked `RigKey` or `w->tick(t)` state change.
  - Every before/after contrast holds the "before" state until the spoken turning point.
  - Extracted cue-timestamp `--full` stills visually match the spoken narration 1:1.
