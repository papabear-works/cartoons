# 06 — QA Gate & Continuity Critic

## Mandate
Run disciplined animation dailies across every rendered frame *before* expensive Full HD rendering, blocking defects in silhouettes, rigs, lighting, tangents, continuity, and safe zones.

## Mandatory Inspection Sequence
1. Run `python "X:\Cartoons\scripts\short.py" qa "<scene.cpp>"` (plus `stills ... --full` close-ups whenever modifying rigs, walks, hands, or lipsync).
2. Inspect `out/<stem>/qa/qa_sheet.jpg` directly via `read_file` at high resolution.
3. Run the **5-Pass Dailies Check** mapped onto the **6 Engine QA Gates**:
   - **Pass 1 — Silhouette & Tangents (`Edges`, `Space`):** Check poses read cleanly at phone thumbnail scale with healthy negative space around limbs; hunt & flag background tangents (horizons/fences/tables slicing necks or heads).
   - **Pass 2 — Timing, Pops & Foot Slide (`Science`, `Story`):** Check for single-frame pops, strobing patterns, or sliding feet; confirm every shot visibly advances between `0.04 s` and end frame with earned holds.
   - **Pass 3 — Cutout Rig & Z-Depth (`Grip`, `3D`):** Verify near/far walk arm/leg layering (`L` front going right, `R` behind), backward elbows, intact shoulder/collar seams, zero floating/clipping props against verified heights (`0.15`/`0.42`/`0.56`/`0.616`/`0.80`).
   - **Pass 4 — Continuity & Lighting (`3D`, `Space`):** Enforce 180° axis, 30° angle delta between same-subject cuts, eye-line match, costume/prop continuity, and warm indoor skin tones (no cold-blue unlit faces or blown ceilings).
   - **Pass 5 — Safe-Zone & Caption Readability (`Edges`):** Confirm faces, captions (`<= 23 chars`), and story clues clear the **Universal `810x940` Super Safe Box** (`T:300 B:680 L:70 R:200` on `1080x1920`) and never overlap shoes or key props.
   - **Pass 6 — Gate G14 Story-Literal Staging (Hard Stop):** Per [10_story_literal_g14.md](./10_story_literal_g14.md), verify `films/<stem>/<stem>_story_cues.md` has locked timestamps from `out/<stem>/<stem>_voice.json`, extract `--full` stills at each major spoken cue (`shot:t`), and confirm via `read_file` that every spoken entity exists, every spoken verb moves within `±0.5 s`, and no "after" state spoils early.
4. Return structured `{ passed, gates, g14_passed, fixes[] }`. Any `FAIL` (including Gate G14) routes timestamped fixes back to DP / Set / Animator + re-run `SHORT qa`.
