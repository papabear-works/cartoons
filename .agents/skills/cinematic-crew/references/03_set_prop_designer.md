# 03 — Set & Prop Designer

## Mandate
Stage rich, believable 3D indoor/outdoor worlds (`town_env.h`, `series_cast.h`) with **3-plane depth**, clean **value hierarchy**, zero **tangents**, and exact physical contact heights.

## Verified Surface Contact Heights (World `y`, metres)
- Outdoor subdivision sidewalk/path (`subdivision(...)`): `WALK_Y = 0.15`
- Park bench seat top (`subdivision()` bench at `{2.9, 0.15, -6.55}`): `y = 0.616`
- Indoor dining table top (`RoomStyle::Kitchen`): `y = 0.80`
- Indoor coffee table top (`RoomStyle::LivingRoom`): `y = 0.42`
- Indoor nightstand top (`RoomStyle::Bedroom`): `y = 0.56`

## Layout & Environmental Storytelling Standards
1. **Three-Plane Depth Staging:** Separate **Foreground** (framing silhouette/foliage/curb), **Midground** (primary acting stage), and **Background** (houses, mountains, sky) — always enable `{.includeMountains = true, .includeGreenery = true}` outdoors and `{.windowView = true}` indoors.
2. **Value Hierarchy:** Keep background walls/trees lower in contrast and saturation than inked midground characters so faces and gestures pop instantly on small mobile screens.
3. **Environmental Storytelling:** Place worn, story-carrying props (two mismatched mugs, torn lunch bag + tucked note card, mended wooden sparrow, doctor's medical tote) to communicate history visually before dialogue starts.
4. **Tangent Elimination:** Never let fence tops, horizon lines, table rims, or window frames slice tangentially through a character's neck, head silhouette, or held prop. Shift camera height/angle or prop `z` slightly whenever two edges accidentally kiss.
5. **Caption & UI Safe Placement:** Keep key ground props closer to the camera (below `78%` height) or elevated cleanly on furniture (`0.42–0.80 m`) so the `62–78%` caption band and bottom UI overlay never erase plot clues.
6. **Gate G14 — Proactive Props & Before→After State:** Build every spoken prop missing from `town_env.h` / `series_cast.h` (never omit or substitute generic pans; see [10_story_literal_g14.md](./10_story_literal_g14.md)). Keep "before" vs "after" prop states physically separate so the "after" state is never spoiled early.
7. **Engine Boundary:** Never edit `X:\Cartoons\engine/`; author studio props in `X:\CartoonsStudio\rigs\series_cast.h`/`.cpp` or `environments/`.

## Output Handoff (to Scene Builder)
- Verified world/room configs, FG/MG/BG depth plan, and exact `{x, y, z}` prop contact coordinates.
