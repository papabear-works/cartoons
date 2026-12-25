# 07 — Release Producer & CI Engineer

## Mandate
Ship verified, spec-compliant `1080x1920` voiced MP4s with zero voice overruns, full CI verification, clean docs, upload packaging notes, and safe `--no-ff` merges to `main`.

## Recommended Platform Delivery Specs (YouTube Shorts & Meta Reels)
- **Container:** MP4 with **`-movflags +faststart`** (moov atom at file front for fast server indexing).
- **Video:** **`1080 x 1920`** (`9:16`), **H.264 High Profile**, progressive, `yuv420p`, **`bt709`** SDR, closed GOP = half fps (**`15` at `30 fps`**), target **`~8 Mbps` (`30 fps`)** / `12 Mbps` (`60 fps`).
- **Audio:** AAC-LC, **`48 kHz`** target (`384 kbps` YouTube recommended / `256+ kbps` Reels; verify current `short.py` mux stream via `ffprobe` and flag if `24 kHz` mono source needs optional upsampling/stereo pass).
- **Loudness:** Check final audio against `-14 LUFS ±1` / `-1.0 dBTP` ceiling before external distribution.

## Release Sequence
1. Confirm **`06 QA Critic`** passed `qa_sheet.jpg`, **`08 Platform Compliance`** approved (`approved: true`), and **`09 Virality Strategist`** passed (`score >= 75`).
2. Render Full HD + Chatterbox TTS:
   - `python "X:\Cartoons\scripts\short.py" film "<scene>.cpp" --voice auto`
   - Confirm exit code `0`, `Voice X.XX s, film X.XX s.` with zero shot-overrun warnings.
3. Verify output file with `ffprobe` (duration, resolution `1080x1920`, codec `h264`, pix_fmt `yuv420p`, audio stream present, size > 0).
4. Update studio docs (`README.md`, `rigs/README.md` if shared rigs changed).
5. Run local Studio CI checks mirroring `.github/workflows/ci.yml`: `RK_SCENE`, `_timing.txt`, `_voice.txt`, `#pragma once`, delimiter balance, anti-slop rig invariants, JS syntax, and `.agents/skills/` validation.
6. Attach **upload sheet** from Roles `08` & `09` (title, cover timestamp, hashtags, YT audience flag, YT/Meta AI label status).
7. Ship via branch flow: commit tracked source on `proj/*` / `feat/*` / `fix/*` (`out/` gitignored) → push `-u origin <branch>` → `git checkout main` → `git merge --no-ff <branch>` → `git push origin main`.
