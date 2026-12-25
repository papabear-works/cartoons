# Modular 2.5D Character Rigs (`studio::rig`)

Reusable cut-out character rigs built outside `engine/` using `rk::Canvas`, `Blend::Card`, camera-facing billboards, and analytical 2-bone IK. Matches the exact 2.5D inked cut-out animation feel of `kit::Actor`.

## Quick start

1. Create `films/<name>/<name>_rigs.cpp`:
   ```cpp
   #include "../../rigs/custom_rig.cpp"
   ```
2. In `films/<name>/<name>.cpp`:
   ```cpp
   #include "../../rigs/custom_rig.h"
   using namespace studio::rig;

   auto spec = presetBuilderRig();
   spec.shoes = ShoeStyle::Sneakers;
   spec.shoeCol = "#2e6fd6";

   auto actor = w->keep(std::make_shared<ModularActor>(spec, RigOpt{.at = {0, WALK_Y, -6.8}, .base = PI}));
   w->add(actor->node);
   actor->key({.t = 0, .dur = 0, .face = "grin", .handPoseR = HandPose::ThumbsUp, .handR = vec2{120, 40}}).live(*w);
   ```

## Customization options (`RigSpec`)

| Category | Enum / Field | Values |
|---|---|---|
| Age & proportions | `AgeGroup`, `scale`, `headScale`, `eyeScale`, `pacifier`, `torsoH`, `shoulderW`, `waistW`, `hipW`, `legLen`, `armLen` | `Adult`, `Kid`, `Baby` (`1 unit = 0.0028 m`) |
| Head shape | `HeadShape` | `Round`, `Oval`, `Square`, `Pear` |
| Hair | `HairStyle` | `Quiff`, `Bob`, `Curls`, `Ponytail`, `Spiky`, `Buzz`, `Bald`, `Pigtails`, `BabyCurl`, `LongWavy`, `Mohawk`, `Bun`, `SideSweep` |
| Eyewear | `Eyewear` | `None`, `RoundGlasses`, `SquareGlasses`, `Shades`, `Visor`, `Monocle` |
| Facial hair | `FacialHair` | `None`, `Moustache`, `Stubble`, `Beard` |
| Upper body | `UpperStyle` | `Jacket`, `Hoodie`, `Tee`, `Polo`, `Coat`, `Cardigan`, `Striped`, `Overalls`, `Onesie`, `Suit`, `Vest`, `DressShirt`, `Tank` |
| Shoulders | `ShoulderStyle` | `Rounded`, `Square`, `Sloped`, `Padded` |
| Sleeves | `SleeveStyle` | `Long`, `Rolled`, `Short`, `Sleeveless` |
| Hand style | `HandStyle` | `Cartoon4`, `Cartoon5`, `Mitten`, `InkBall` |
| Hand pose | `HandPose` | `Relaxed`, `Open`, `Point`, `Fist`, `Grip`, `Peace`, `ThumbsUp`, `Wave` |
| Lower body | `LowerStyle` | `Pants`, `Shorts`, `Cargo`, `Joggers`, `Skirt`, `Diaper`, `Jeans`, `TrackPants`, `PleatedSkirt` |
| Feet / shoes | `ShoeStyle` | `Sneakers`, `Boots`, `Loafers`, `Sandals`, `Barefoot`, `Booties`, `HighTops`, `Heels`, `SlipOns` |

## Built-in presets

- `presetMaxRig()` — Round head, quiff, round glasses, teal jacket, rounded shoulders, long sleeves, `Cartoon4` hands, straight pants, red sneakers
- `presetIvyRig()` — Bob hair, coral coat, sloped shoulders, rolled sleeves, `Cartoon5` hands, pleated skirt, brown boots
- `presetGusRig()` — Pear head, buzz cut + moustache, mustard cardigan, padded shoulders, rolled sleeves, `Mitten` hands, cargo pants, loafers
- `presetLeoRig()` — Curls, striped shirt, square shoulders, short sleeves, `Cartoon4` hands, shorts, sandals
- `presetBuilderRig()` — Square head, spiky hair, shades, orange hoodie, square shoulders, sleeveless, `Cartoon5` hands, joggers, yellow lugged boots
- `presetKidRig()` — `Kid` age (`scale = 0.72`, `headScale = 1.15`, `eyeScale = 1.12`), `Pigtails` with hair ties, `Overalls`, `Shorts`, red sneakers
- `presetBabyRig()` — `Baby` age (`scale = 0.50`, `headScale = 1.34`, `eyeScale = 1.24`), `BabyCurl` tuft, `pacifier`, rosy cheeks, `Onesie`, `Diaper`, `Mitten` hands, pink `Booties`

Recurring drama series cast presets (`series_cast.h`, include sibling `<scene>_cast.cpp`):
- `presetArthurRig()` (retired grandpa Arthur), `presetClaireRig()` (single mom Claire), `presetEvelynRig()` (kind neighbor Evelyn), `presetSamRig()` (village doctor Sam), plus props (`coffeeMug`, `carvedSparrow`, `paperLunchBag`, `noteCard`, `medicineTote`).

## Animation keys (`RigKey`)

Supports `face` (`content`, `cheerful`, `grin`, `happy`, `laugh`, `smug`, `wink`, `surprised`, `shock`, `panic`, `nervous`, `angry`, `sad`, `tired`, `asleep`, `wince`, `dazed`), `gaze`, `browL`/`browR`, `talk` (`"happy"`, `"calm"`, `"angry"`, `"shout"`, `"worried"`, `"off"` — D-shape viseme lipsync with sculpted upper/lower teeth, burgundy palate, and tongue), automatic blinks (`blink` override), `yaw`, `lean`, `tilt`, `pop`, `squat`, `handPoseL`/`handPoseR`, `handL`/`handR`, `gripL`/`gripR`, `at` + `walk` + `stride`, and `sweat`. Also supports `beltCol` waistband/buckle rendering on tucked tops + trousers/shorts, and `eyewearCol` tinting across glasses & visors.

Visual test & golden parity scene: [../films/rig_showcase/rig_showcase.cpp](../films/rig_showcase/rig_showcase.cpp) (includes `golden_compare` side-by-side with `kit::Actor("max")`; CI enforces 2-pass silhouettes, bounded arm bends, and `--full` close-up verification).
Interactive preview & C++ code generator: [rig_customizer.html](rig_customizer.html) (open directly in any browser — no server needed).
