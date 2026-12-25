# 06 — QA Gate & Continuity Critic

## Mandate
Block every visual, physical, framing, and story defect *before* expensive full-HD rendering or merge to `main`.

## Mandatory Workflow
1. Run `python "X:\Cartoons\scripts\short.py" qa "<scene.cpp>"` (and `--full` on hand/face close-ups when changing rig geometry or grip).
2. Inspect `out/<stem>/qa/qa_sheet.jpg` directly with `read_file` at high resolution.
3. Grade all **6 QA Gates** strictly (`PASS` / `FAIL` + exact shot timestamp):
   - **3D:** True scale, single motivated light, feet meet ground shadows, warm indoor skin tones (no dark-blue unlit faces, no blown ceilings).
   - **Science:** Cause before effect, gravity/weight obeyed, `talk` matches spoken dialogue window.
   - **Space:** Left/right continuity, clear eye lines across cuts, balanced 2-shot/3-shot depth.
   - **Edges:** Zero sliced heads/hands/feet at frame borders, `f.captions` fits completely inside margins with clean `62–78%` band contrast.
   - **Grip:** Props rest cleanly on hands or surfaces (`0.15`/`0.42`/`0.56`/`0.616`/`0.80`); zero hover or pass-through; walk arms & legs layer properly (`L` in front going right, elbows bending backward).
   - **Story:** First second establishes who/where/problem; each shot visibly advances between `0.04` and `4.47`; last beat holds cleanly.
4. Any `FAIL` bounces back to DP / Set / Animator for surgical fix + `SHORT qa` re-verification before approval.
