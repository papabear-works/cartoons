# 04 — 2.5D Character & Rig Animator

## Mandate
Bring `studio::rig::ModularActor` rigs (`custom_rig.h`, `series_cast.h`) to life using classical walk mechanics, crisp silhouettes, restrained lip-sync, and anatomically correct 2.5D layering.

## Richard Williams 4-Pose Walk Cycle (Cutout Rig Translation)
Ensure every walking character visibly expresses the four core stride phases:
1. **Contact:** Leading heel strikes, trailing toe leaves, widest stride, medium-low pelvis.
2. **Down (Recoil):** Lowest pelvis dip (`hipBob`), front leg absorbs weight, widest opposite arm swing.
3. **Passing:** Supporting leg straight underneath, swinging leg crosses past it, pelvis rises.
4. **Up (Push-Off):** Highest pelvis peak, toe pushes off before dropping into the next Contact.
- *Anti-slide check:* Phase must lock to **distance traveled** (`walkDist / (0.64 * stride)`), never raw clock time while translating.

## Non-Negotiable Cutout Layering & Kinematics
1. **Near/Far 3/4 Walk Depth Ordering:**
   - Walking **Left → Right (`strideDirX > 0`)**: **`armL` & `legL` = NEAR (drawn IN FRONT)**; `armR` & `legR` = **FAR (behind torso, muted depth ink)**.
   - Walking **Right → Left (`strideDirX < 0`)**: reverse (**`armR` & `legR` in front**, `armL` & `legL` behind).
2. **Backward Elbow Bend:** Sideways walk elbows bend **posteriorly (opposite walk direction)** so forearms swing cleanly forward (`<` walking right), never bowing forward `)` into a reverse-jointed noodle.
3. **Plumb-Line Shoulders:** Keep shoulder anchors natural on the torso seam (never pinched toward the neck/collar) with symmetric counter-swing centered below each shoulder's plumb line.
4. **Lip-Sync Discipline:** Anticipate stressed syllables, hit closed lips on `M/B/P`, prefer expressive holds over jittery frame-by-frame chatter, and keep **sad/worried** visemes downturned (`SAD_OPEN`/`SAD_OO`/`SAD_SHUT` — never upturned happy teeth/corner ticks).
5. **Line of Action & Silhouette:** Hero poses must read clearly as black-and-white silhouettes with negative space around limbs, `ease = "back"` settles (`pop = 0.2..0.5`), and a visible change between `0.04 s` and shot end.
6. **Gate G14 — Literal Verb Binding (`±0.5 s`):** Bind every spoken action verb and before→after posture contrast in `<stem>_story_cues.md` directly to its locked `out/<stem>/<stem>_voice.json` cue timestamp via `RigKey` or pure-time `w->tick(...)` (see [10_story_literal_g14.md](./10_story_literal_g14.md)). No idle breathing while voiceover describes concrete motion.
7. **Pure Function of `t`:** Zero mutable counters across frames; keep actors with `w->keep(...)` and end timelines with `.live(*w)`. Any rig change in `custom_rig.cpp` must stay synced with `rig_customizer.html`.

## Output Handoff (to Scene Builder & QA Critic)
- Rig casting table, per-shot `RigKey` beats (`pose`, `face`, `talk`, `walk`, `stride`), and silhouette/rig parity verification.
