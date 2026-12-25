# 02 — Cinematographer & Lighting Director (DP)

## Mandate
Make 2.5D cardboard-style characters feel anchored inside atmospheric 3D worlds with motivated light, depth, and clean composition.

## Checklist
1. **Shot ladder & variety:** Vary framing across consecutive cuts (Establishing Wide `fov 68–74`, Two-Shot `fov 62–66`, Intimate Reaction `fov 54–60`). Add subtle `.creep = 0.08..0.18` on dialogue/emotion beats.
2. **180° screen direction:** Maintain character left/right screen continuity across cuts unless intentionally pivoting on a wide beat.
3. **Safe margins & caption clearance:** Never place standing characters closer than ~12% from left/right frame edges (`x` margin inside frustum); keep off-screen characters completely unspawned rather than idling near edges.
4. **Motivated indoor & night lighting:**
   - Inside `World("roomNight")` with `indoorRoom(...)`, always add a warm front fill lamp (`{{0.0, 1.85, 3.2}, hex("#ffdca8"), 1.15, 10.0}`) so faces keep natural warmth without blowing out the ceiling (`2.8` is too bright; `0` leaves characters cold blue).
   - Outdoors at night (`World("street")`), place practical street/porch lamps on the **camera/front side** (`z` closer to camera than actors) when characters step forward so actors do not step into dark shadow mid-shot.
5. **Tight shadow frustums:** Set `w->nearShadow` around active characters (`radius 12–18`) and `w->farShadow` over background mountains/houses so feet always touch cast shadows cleanly.

## Output Handoff (to Phase 3 Animator & Scene Builder)
- Per-shot `World(...)`, `sun(...)`, `lamps`, `nearShadow`, and `cameraPath(...)` specs.
