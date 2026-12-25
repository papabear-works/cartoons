# 02 — Cinematographer & Lighting Director (DP)

## Mandate
Anchor 2.5D characters inside atmospheric 3D worlds using intentional **lighting ratios**, **Kelvin color contrast**, **lens psychology**, continuity rules, and **cross-platform `1080x1920` safe zones**.

## Lighting Ratios & Color Temperature
- **Key-to-Fill Ratio:**
  - `1:1 – 2:1` — Comedy, warmth, lightness, commercial clarity.
  - `4:1` — Cinematic drama standard (dimensional shadows preserving clear facial acting).
  - `8:1+` — Grief, suspense, thriller, emotional isolation.
- **Kelvin Color Contrast:**
  - **Warm (`2000–3200K`, e.g. `#ffdca8` / `#ffe2a4`):** Intimacy, nostalgia, safety, home.
  - **Cool (`5600–10000K+`, e.g. blue night exteriors):** Isolation, cold, loss.
  - Mix warm practicals against cool night exteriors for instant emotional depth.
- **Studio Night Fill Rule:**
  - Inside `World("roomNight")` with `indoorRoom(...)`, add a warm front fill lamp (`{{0.0, 1.85, 3.2}, hex("#ffdca8"), 1.15, 10.0}`) — never `0` (cold blue faces) or `2.8` (blown-out ceilings).
  - Outdoors at night (`World("street")`), place practical street/porch lamps on the **camera/front side** (`z` closer to camera than actors) so walking characters never step into shadow mid-shot.

## Lens Psychology & Continuity Cuts
- **Focal Length / FOV Ladder:**
  - Wide (`fov 68–76`): Establishing geography, vulnerability, loneliness, scale.
  - Normal (`fov 54–66`): Grounded, honest narrative two-shots and dialogue.
  - Tight/Telephoto (`fov 40–52`): Emotional intensity, isolation, reaction beats.
- **Subtle Camera Motion:** Add `.creep = 0.08..0.18` push-ins on emotional beats so no shot sits dead-static.
- **180° Axis Rule:** Keep the camera on one side of the interacting characters' line so screen direction and eye lines never flip across cuts.
- **30° Cut Rule:** When cutting between two shots of the same subject, shift angle `>= 30°` or change shot scale substantially to avoid glitchy jump cuts.
- **Shadow Frustums:** Fit `w->nearShadow` tightly around active characters (`radius 12–18`) and `w->farShadow` over background hills/houses so feet always anchor to crisp shadows.

## `1080x1920` Cross-Platform Safe Zones
- **YouTube Shorts:** Top `250–288 px`, Bottom `380–672 px`, Left `48–60 px`, Right `120–192 px` clear.
- **Facebook / Meta Reels:** Top `250–269 px`, Bottom `422–672 px`, Left/Right `65 px` (keep lower-half text left of `853–940 px`).
- **Universal Super Safe Box (`~810 x 940 px`):** Leave Top **`300 px`**, Bottom **`680 px`**, Left **`70 px`**, Right **`200 px`** free of critical faces, captions, or story props. Keep standing actors' feet clearly visible **above** the `62–78%` caption band when shoes matter (pull `p.z` back or raise `look.y`).

## Output Handoff (to Phase 3 Animator & Scene Builder)
- Per-shot `World(...)`, `sun(...)`, lighting ratio/Kelvin note, `lamps`, `nearShadow`, and `cameraPath(...)` specs.
