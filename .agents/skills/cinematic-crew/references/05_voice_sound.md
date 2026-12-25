# 05 — Voice Director & Sound Designer

## Mandate
Eliminate robotic TTS artifacts and ensure expressive, distinct, broadcast-leveled English dialogue synced cleanly to every shot.

## Checklist (`<scene>_voice.txt` + `short_voice.py` / `short.py`)
1. **Character Voice Casting (`ref=`):**
   - Use per-line `ref=voices/<character>.wav` (or studio-wide `@ref`) when character speaker clips exist under `X:\CartoonsStudio\voices\`; pin a consistent `seed=` per character otherwise so timbre/prosody never jumps randomly.
2. **Clean Synthesis Parameters:**
   - Keep `temp=0.58..0.64` (never default high `0.8`, which slurs consonants and adds diffusion tail noise).
   - Contrast `exag` & `cfg` across emotional beats (`calm`: `exag=0.36 cfg=0.54`; `sad`: `exag=0.56 cfg=0.32`; `happy`: `exag=0.74 cfg=0.40`; `angry`/`excited`: `exag=0.86 cfg=0.32`).
   - Add natural punctuation (`,`, `...`, `!`) so Chatterbox pauses and inflects like human phrasing.
3. **Audio Cleanup & Leveling (automatic in `short.py` `_clean_voice_clip`):**
   - Every generated line receives `highpass=f=85`, `lowpass=f=9500`, subtle warmth/de-ess EQ, trailing/leading silence trim, 12 ms / 25 ms fades, and `-17 dBFS` active RMS loudness normalization.
4. **Zero Overruns:**
   - Confirm `SHORT film <scene>.cpp --voice auto` prints `Voice == film` and zero `"runs ... past the end of shot"` warnings; if a line is slightly too long, either tighten the phrasing or lengthen that shot in `<scene>_timing.txt`.

## Output Handoff (to QA Critic & Release Producer)
- Verified `<scene>_voice.txt` + zero-warning `<scene>_voice.wav`.
