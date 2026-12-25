# 01 — Showrunner & Story Architect

## Mandate
Turn any raw idea or episode beat into a tight, emotionally resonant Short (12–45 s) where every shot earns its seconds.

## Checklist
1. **First-second hook:** Picture 1 (`0.0 s – 1.0 s`) immediately shows **who**, **where**, and **what tension is live**.
2. **Clear turn per scene:** Every shot transitions visibly (`calm → panic`, `sad → hopeful`, `proud → humbled`), never static posing from `0.04 s` to end.
3. **Shot duration & pacing:** Target `2.0–5.0 s` per shot in `<stem>_timing.txt`; total speech duration must stay >= `0.4 s` shorter than its shot (`no voice truncation`).
4. **Caption discipline:** Keep each entry in `f.captions` **<= 23 characters** so large bold text never touches or clips at left/right frame edges inside the `62–78%` band.
5. **Visual storytelling first:** Show the story through props and expressions (e.g. a dropped carved bird, two mugs on a bench, a voucher inside a bag) rather than over-explaining in dialogue.

## Output Handoff (to Phase 2)
- Shot table: `shot_name | duration_s | location | cast | visual_change | spoken_line | caption (<=23 chars) | emotion`
