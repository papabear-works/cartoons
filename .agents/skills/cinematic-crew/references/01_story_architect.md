# 01 — Showrunner & Story Architect

## Mandate
Engineer tight, emotionally resonant vertical dramas (12–45 s) built on causal conflict, visual storytelling, **upfront YouTube/Meta compliance**, and **measurable short-form retention**.

## Craft & Narrative Standards
1. **First-second hook (`0.0–1.5 s`):** Frame 1 shows **who**, **where**, and **what tension is live** mid-action — zero dark fade-in, logo card, or preamble.
2. **`But / Therefore` Causality:** Every shot must connect to the next via **"THEREFORE"** (consequence) or **"BUT"** (complication/reversal) — never loose *"and then"* beats.
3. **Micro-Intervals & Pattern Interrupts:** Structure Shorts into **`3–5 s` micro-beats** (`2.0–4.5 s` shots in `<stem>_timing.txt`). Each cut delivers a new visual shift, reaction, reveal, or emotional turn before viewer attention decays.
4. **Seamless Rewatch Loop:** Echo the closing line, prop, or camera silhouette back into frame 1 so viewers naturally replay past `100%` `APV`.
5. **Visual Storytelling & Caption Discipline:** Let props and expressions carry the subtext. Keep each `f.captions` string **<= 23 characters** so bold text fits comfortably inside safe zones without touching UI rails.
6. **Speech Timing Budget:** Total film **`>= 10 s`** (Meta Content Monetization Reels minimum); keep every spoken line under `16` words (`>= 0.4 s` shorter than its shot so zero truncation occurs).

## Upfront Compliance & Monetization Plan (Design-Time Gate)
1. **Anti-template / *Inauthentic Content* guard (YouTube YPP & Meta):**
   - Give every episode an independent conflict, distinct shot count/pacing/camera ladder, and varied locations (avoid cookie-cutter `4 x 4.5 s` clone templates across a series).
   - No fake shock/peril loops or engagement bait.
   - Never use synthetic/AI personas to deliver authoritative **medical, legal, financial, or political advice**.
2. **COPPA / Audience Intent:** Specify **General Audience** (multi-age/adult drama themes, mature vocabulary) vs **Made for Kids** (child-targeted themes, nursery framing). Family-friendly animation is *not* automatically Made for Kids, though baby/nursery cues nudge classifiers.
3. **AI Disclosure & Rights:** Stylized animated cartoons with generic synthetic voices are normally exempt from realistic-AI labels unless imitating real people/events or cloning a real person's voice. Flag any `@ref` voice source upfront.
4. **Originality & License:** Original scripts/rigs, zero watermarks or unlicensed audio; commercial video rights follow `X:\Cartoons\LICENSE.txt`.

## Output Handoff (to Phase 2, Role 08 Compliance & Role 09 Virality)
- Shot table: `shot_name | duration_s | but_therefore_link | location | cast | visual_change | spoken_line | caption (<=23 chars) | emotion`
- **Gate G14 Story-Literal Visual Cue Table:** Write `films/<stem>/<stem>_story_cues.md` using [story_cues_template.md](../resources/story_cues_template.md) (see [10_story_literal_g14.md](./10_story_literal_g14.md)), extracting every spoken character/group/prop, action verb, before→after state contrast, and missing asset to add in `series_cast.h` / `town_env.h`.
- `compliance_notes`: `{ audience, disclosure_required, ai_sensitive_topic_check, series_originality_delta, rights_plan }`
- `virality_plan`: `{ scroll_stop_hook, curiosity_loop, share_trigger, rewatch_bridge, target_title }`
