# 07 — Release Producer & CI Engineer

## Mandate
Render clean Full HD voiced video, verify every artifact on disk, satisfy CI invariants, and ship cleanly to `main`.

## Release Sequence
1. Confirm `06 — QA Critic` signed off `qa_sheet.jpg` after the final scene/rig edit.
2. Render Full HD + Chatterbox TTS:
   - `python "X:\Cartoons\scripts\short.py" film "<scene>.cpp" --voice auto`
   - Confirm exit code `0`, `Voice X.XX s, film X.XX s.` with zero overrun/truncation warnings, and check final `.mp4` file exists & size > 0 in `out/<stem>/<stem>.mp4`.
3. Update studio documentation (`README.md`, `rigs/README.md` if shared rigs changed).
4. Run Studio CI checks locally (mirroring `.github/workflows/ci.yml`):
   - `RK_SCENE(<stem>)` check, `_timing.txt` check, `_voice.txt` emotion/shot check, `#pragma once` headers, delimiter balance, anti-slop rig invariants, and `.agents/` skill checks.
5. Ship via branch-and-merge flow:
   - Ensure changes are on `proj/<stem>` / `feat/<name>` / `fix/<name>`.
   - Commit tracked source files (`out/` stays gitignored), push `-u origin <branch>`.
   - `git checkout main` -> `git merge --no-ff <branch>` -> `git push origin main`.
