# 05 — Voice Director & Sound Designer

## Mandate
Eliminate robotic TTS artifacts and deliver warm, expressive, broadcast-leveled English dialogue tailored for phone speakers on YouTube Shorts and Meta Reels.

## Mobile Broadcast Audio Targets
- **Integrated Loudness Target:** **`-14 LUFS ±1 LU`** (both YouTube Shorts and Meta Reels normalize loud mixes down and do not boost quiet ones).
- **True Peak Ceiling:** **`-1.0 dBTP`** max (prevents inter-sample clipping after AAC compression).
- **Dialogue EQ & Glue:**
  - High-pass **`80–85 Hz`** (kill rumble/thumps).
  - Boxy cut **`-2 to -4 dB @ 300–500 Hz`** if voice sounds muddy.
  - Presence lift **`+1 to +2 dB @ 2–4 kHz`** for crisp phone-speaker intelligibility.
  - De-ess / diffusion-hiss tame (`6.5 kHz` dip, `9.5 kHz` low-pass) + gentle `2:1–3:1` compression.
  - *Note:* `short.py` `_clean_voice_clip()` currently runs `HPF 85 Hz`, `LPF 9.5 kHz`, warmth/de-ess EQ, silence-tail trim, `12/25 ms` fades, and `-17 dBFS` active RMS leveling at `24 kHz` mono (`192k` AAC). Final `48 kHz` stereo `-14 LUFS / -1.0 dBTP` mastering is recommended whenever adding music/ambience beds.
- **Music & Ambience Ducking (when beds are added):**
  - Keep music bed **`-24 to -32 dB`** (`6–8 dB` below dialogue), sidechain-ducked **`3–5 dB`** during speech, with a **`2–4 dB` EQ pocket carved at `1–3 kHz`**.

## Chatterbox TTS Best Practices (`_voice.txt` + `short_voice.py`)
1. **Reference Clip (`ref=voices/<char>.wav`):**
   - Use **`10–30 s`** clean mono WAV (`>= 16 kHz`), zero music/noise/reverb, tone matching target performance (avoid `< 3 s` or `> 40 s`).
   - Use per-line `ref=` for multi-character casts; otherwise pin a consistent `seed=` per character.
2. **Parameter Tuning Order (tune `exag` & `cfg` before `temp`):**
   - **`exaggeration`:** `0.40–0.60` stable narration (`calm`/`sad`); `0.70–0.90` dramatic dialogue (`happy`/`angry`/`excited`). Above `0.8` risks pitch spikes — use selectively.
   - **`cfg_weight`:** `0.50` default; lower to **`~0.30–0.35`** to slow/relax fast delivery or pair cleanly with higher `exaggeration`.
   - **`temperature`:** Keep **`0.58–0.66`** for clean articulation without vowel slurring or trailing warble (avoid `>= 0.8` unless chasing variance).
   - **`repetition_penalty`:** Default `1.1–1.2` (`1.3` only if phrase looping appears).
3. **Phrasing, Sync & Gate G14 Timestamp Lock:** Punctuate naturally (`,`, `...`, `!`), run `short.py voice <scene>.cpp`, and backfill exact `start–end` timestamps (`±0.25 s`) from `out/<stem>/<stem>_voice.json` into `films/<stem>/<stem>_story_cues.md` (see [10_story_literal_g14.md](./10_story_literal_g14.md)). Verify `SHORT film <scene>.cpp --voice auto` prints **`Voice == film`** with zero `"runs ... past the end of shot"` warnings.

## Output Handoff (to QA Critic & Release Producer)
- Verified `<scene>_voice.txt`, clean `<scene>_voice.wav`, and per-line timing table with zero overruns.
