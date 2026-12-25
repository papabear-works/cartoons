# 01 — Showrunner & Story Architect

## Mandate
Turn any raw idea or episode beat into a tight, emotionally resonant Short (12–45 s) where every shot earns its seconds **and** ships ready for **YouTube/Meta monetization** and **high short-form retention**.

## Checklist
1. **First-second hook (`0.0–1.5 s`):** Picture 1 immediately shows **who**, **where**, and **what tension is live** — zero preamble or dark fade-in.
2. **Open curiosity loop & turn:** Plant a question or emotional tension in shot 1; change beats visibly every `1.8–4.0 s` (`calm → panic`, `sad → hopeful`, `proud → humbled`); deliver the payoff in the final 20%.
3. **Seamless rewatch loop:** Where possible, end on a frame/line that echoes cleanly back into shot 1 so viewers naturally replay (`APV > 100%`).
4. **Shot duration & pacing:** Target `2.0–4.5 s` per shot in `<stem>_timing.txt`; total film >= `10 s` (Facebook Content Monetization Reels minimum) and speech duration >= `0.4 s` shorter than its shot (`no voice truncation`).
5. **Caption discipline:** Keep each entry in `f.captions` **<= 23 characters** so large bold text never touches or clips at left/right frame edges inside the `62–78%` band.
6. **Visual storytelling first:** Show the story through props and expressions (e.g. a dropped carved bird, two mugs on a bench, a voucher inside a bag) rather than over-explaining in dialogue.

## Upfront Platform Compliance & Monetization Plan (Design-Time Gate)
Plan these **before** any animation or rendering begins so the team never builds demonetizable content:
1. **Anti-template / Inauthentic Content guard (YouTube YPP & Meta):**
   - Give every episode an independent conflict, distinct shot count/pacing/camera ladder, and varied settings (avoid mass-produced, identical `4 x 4.5 s` templates or minor-edit swaps across a series).
   - No engagement-bait, fake shock/peril loops, or manipulative disaster fakes.
   - Never use synthetic/AI character personas to give authoritative **medical, legal, financial, or political advice**.
2. **Audience classification (COPPA / YouTube "Made for Kids"):**
   - Decide explicitly whether the story targets **General Audience** (multi-age/adult drama themes, mature vocabulary, non-nursery framing) or **Made for Kids** (child-targeted themes, nursery songs, toy/play focus). Remember: stylized family-friendly animation is *not* automatically Made for Kids, but baby/nursery framing nudges automated classifiers.
3. **AI Disclosure & Voice Rights plan:**
   - Stylized 2D/2.5D animated cartoons generally do **not** require YouTube/Meta realistic-AI labels, *unless* visuals look real or a synthetic voice mimics/clones a **real person** without disclosure/consent. Flag any planned `@ref` voice source upfront.
4. **Originality & Third-Party IP:**
   - Original plots, custom rigs/sets, no third-party watermarks, copyrighted clips, or unlicensed audio. Confirm commercial use complies with `X:\Cartoons\LICENSE.txt`.

## Output Handoff (to Phase 2, Role 08 Compliance & Role 09 Virality)
- Shot table: `shot_name | duration_s | location | cast | visual_change | spoken_line | caption (<=23 chars) | emotion`
- `compliance_notes`: `{ audience, disclosure_required, ai_sensitive_topic_check, series_originality_delta, rights_plan }`
- `virality_plan`: `{ scroll_stop_hook, curiosity_loop, share_trigger, rewatch_bridge, target_title }`
