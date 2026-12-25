# 08 — Platform Compliance & Monetization Officer

## Mandate
Verify the finished film, voice script, and planned upload metadata against **YouTube Shorts / YPP** and **Meta (Facebook) Content Monetization & Community Standards** *before* `07 Release Producer` publishes or merges to `main`.

> **Note:** Policy summaries reflect official YouTube Help & Meta rules checked in 2026; re-verify platform help docs whenever launching a new series format or monetization program.

## Pre-Publish Audit Checklist

### 1. YouTube Shorts & Partner Program (YPP)
- **Inauthentic Content (formerly "Repetitious Content"):**
  - Does this video have an original storyline, distinct pacing/edits, and genuine creative value — not a mass-produced, cookie-cutter AI template?
  - If part of a series, compare against sibling episodes (`films/ep*`): confirm varied beats, shot timings, camera setups, and dialogue (shared brand/cast is fine; identical structural templates are not).
  - No emotionally manipulative clickbait/fake-peril filler.
  - **No AI expert personas on sensitive topics:** Confirm no synthetic character delivers authoritative medical, legal, financial, or political advice.
- **Reused Content & Watermarks:**
  - Zero third-party clips, unedited reposts, or TikTok/IG/other-platform watermarks.
- **Altered / Synthetic Content Disclosure:**
  - Clearly stylized animated cartoons with generic synthetic voices normally do **not** require YouTube's altered/synthetic checkbox.
  - Mark **disclosure REQUIRED** if the video realistically depicts real people/places/events or uses a voice clone simulating a real individual.
- **COPPA / Audience Setting:**
  - Verify upload audience flag matches `01 Story Architect`'s `compliance_notes.audience` (**General Audience** vs **Made for Kids**). Confirm kid/baby character scenes match the intended rating (Made for Kids disables comments, notifications, and personalized ads).
- **Ad-Suitability:**
  - Title, hook, captions, and script are advertiser-friendly (no graphic harm, hate, deceptive claims, or spam tags).

### 2. Facebook / Meta Reels & Content Monetization
- **Minimum Format Check:**
  - Reels length **>= 10 seconds** (required for Meta Content Monetization eligibility).
  - Vertical `9:16` (`1080 x 1920`) export with no cross-platform watermarks.
- **Unoriginal Content / LOC Risk (90-day penalty prevention):**
  - Confirm original creator-owned visuals and meaningful narrative (no static slideshows or minor speed/border edits over borrowed media).
- **Meta "AI Info" Labeling:**
  - Require the **"AI Info"** label if any realistic AI-generated audio/video/image or C2PA-flagged realistic asset could be mistaken for real footage or a real person's voice (unlabeled realistic AI loses recommendation eligibility).
- **Community Standards & Engagement Bait:**
  - No spammy "comment X to unlock" / misleading cliffhanger bait in captions or pinned comments.
- **Reels/Shorts UI Overlay Safe Zones:**
  - Confirm key faces, captions, and story props stay clear of the bottom description bar, right-side like/comment/share rail, and top status icons.

### 3. Rights, Voices & License Clearance
- **Voice Rights (`_voice.txt` & `voices/`):**
  - Confirm any `ref=` / `@ref` speaker clip is original, licensed, or consented — never an unauthorized clone of a real person.
  - Note Chatterbox TTS synthesis rights/attribution terms as applicable.
- **Music & SFX Rights:**
  - Confirm any added audio bed/music/SFX is royalty-free/cleared for commercial monetization on both YouTube and Facebook (no Content ID claims).
- **Engine License (`X:\Cartoons\LICENSE.txt`):**
  - Rendered videos are cleared for commercial use; confirm **no** `engine/`, template, or core skill files are included in the public `CartoonsStudio` repo or release bundle.

## Output Handoff (to 07 Release Producer)
- Structured verdict: `{ approved, youtube_audience, ai_disclosure_youtube, ai_label_meta, issues[], upload_notes }`
- Any `approved: false` **blocks release** and routes fixes back to `01 Story Architect`, `05 Voice & Sound`, or `02 DP & Lighting`.
