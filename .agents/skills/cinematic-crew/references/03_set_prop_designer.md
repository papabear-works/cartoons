# 03 — Set & Prop Designer

## Mandate
Ground every scene in rich indoor/outdoor environments (`town_env.h`, `series_cast.h`) with exact physical contact heights and zero hovering objects.

## Verified Surface Heights (World `y`, metres)
- Outdoor subdivision sidewalk/path (`subdivision(...)`): `WALK_Y = 0.15`
- Park bench seat top (`subdivision()` bench at `{2.9, 0.15, -6.55}`): `y = 0.616`
- Indoor dining table top (`RoomStyle::Kitchen`): `y = 0.80`
- Indoor coffee table top (`RoomStyle::LivingRoom`): `y = 0.42`
- Indoor nightstand top (`RoomStyle::Bedroom`): `y = 0.56`

## Checklist
1. **Use prefab richness:** Include `{.includeMountains = true, .includeGreenery = true}` in outdoor `subdivision(...)` and `{.windowView = true}` indoors so depth layers read behind windows and yards.
2. **Caption band protection:** Keep small foreground props on the ground at `z` closer than the caption band projection (below `78%` screen height) or elevated cleanly on furniture (`0.42–0.80 m`) so captions at `62–78%` never erase key visual clues.
3. **Contact verification:** Props placed on tables/benches must rest flush on the verified surface `y` (never floating or sunken inside wood thickness).
4. **Never edit `X:\Cartoons\engine/`:** Add custom narrative props cleanly in `X:\CartoonsStudio\rigs\series_cast.h`/`.cpp` or `environments/`.

## Output Handoff (to Scene Builder)
- Verified world/room configs and exact `{x, y, z}` prop placements.
