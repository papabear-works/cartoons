#pragma once
// Modular 2.5D character rig library (outside engine/, same inked cut-out animation feel).
// Features:
//   - Full character reference customization (head shape, skin, hair, eyewear, facial hair, outfit)
//   - Improved hands drawing & style (cartoon4, cartoon5, mitten, inkBall + 8 hand poses)
//   - Feet & shoes styles (sneakers, boots, loafers, sandals, barefoot)
//   - Lower body customization (pants, shorts, cargo, joggers, skirt)
//   - Shoulders & sleeves customization (rounded, square, sloped, padded + long, rolled, short, sleeveless)
//   - Smooth 2-bone analytical IK for arms (with .gripL/.gripR 3D world targets) & legs (walk cycle)

#include "kit.h"
#include "rk/canvas.h"

namespace studio::rig {
using namespace rk;

enum class AgeGroup { Adult, Kid, Baby };
enum class HeadShape { Round, Oval, Square, Pear };
enum class HairStyle { Quiff, Bob, Curls, Ponytail, Spiky, Buzz, Bald, Pigtails, BabyCurl, LongWavy, Mohawk, Bun, SideSweep };
enum class Eyewear { None, RoundGlasses, SquareGlasses, Shades, Visor, Monocle };
enum class FacialHair { None, Moustache, Stubble, Beard };

enum class UpperStyle { Jacket, Hoodie, Tee, Polo, Coat, Cardigan, Striped, Overalls, Onesie, Suit, Vest, DressShirt, Tank };
enum class ShoulderStyle { Rounded, Square, Sloped, Padded };
enum class SleeveStyle { Long, Rolled, Short, Sleeveless };

enum class HandStyle { Cartoon4, Cartoon5, Mitten, InkBall };
enum class HandPose { Relaxed, Open, Point, Fist, Grip, Peace, ThumbsUp, Wave };

enum class LowerStyle { Pants, Shorts, Cargo, Joggers, Skirt, Diaper, Jeans, TrackPants, PleatedSkirt };
enum class ShoeStyle { Sneakers, Boots, Loafers, Sandals, Barefoot, Booties, HighTops, Heels, SlipOns };

/** Complete character reference sheet — pure data, easy to clone & mix-and-match. */
struct RigSpec {
  std::string name = "custom";
  AgeGroup age = AgeGroup::Adult;

  // Proportions (figure units, 1 unit = 0.0028 m)
  double scale = 1.0;
  double headScale = 1.0;    // >1 for kids (1.14) and babies (1.32)
  double eyeScale = 1.0;     // >1 for larger kid/baby eyes
  double torsoH = 186.0;
  double shoulderW = 64.0;   // half-width at shoulders
  double waistW = 58.0;      // half-width at waist
  double hipW = 66.0;        // half-width at hips
  double legLen = 250.0;     // hip to ankle
  double armLen = 195.0;     // shoulder to wrist
  bool pacifier = false;     // optional baby pacifier

  // Head & face
  HeadShape headShape = HeadShape::Round;
  std::string skin = "#fcf1de";
  std::string blush = "#f2b2a4";
  HairStyle hair = HairStyle::Quiff;
  std::string hairCol = "#b4552a";
  std::string hairDark = "#6e2f18";
  std::string hairHi = "#d9783a";
  Eyewear eyewear = Eyewear::None;
  std::string eyewearCol = "#202430";
  FacialHair facialHair = FacialHair::None;

  // Upper body & shoulders
  UpperStyle upper = UpperStyle::Jacket;
  ShoulderStyle shoulder = ShoulderStyle::Rounded;
  SleeveStyle sleeve = SleeveStyle::Long;
  std::string topCol = "#1fa5a1";
  std::string topShade = "#0e6468";
  std::string topAccent = "#f7efdd";
  std::string trimCol = "#f08a3c";

  // Hands
  HandStyle handStyle = HandStyle::Cartoon4;
  HandPose defaultHandL = HandPose::Relaxed;
  HandPose defaultHandR = HandPose::Relaxed;

  // Lower body
  LowerStyle lower = LowerStyle::Pants;
  std::string lowerCol = "#2c3148";
  std::string lowerShade = "#1c2030";
  std::string beltCol = "#4a3222";

  // Feet / shoes
  ShoeStyle shoes = ShoeStyle::Sneakers;
  std::string shoeCol = "#d94534";
  std::string soleCol = "#f4efe2";
  std::string sockCol = "#f5f0e6";
};

/** Built-in modular presets showcasing different rigs & proportions. */
RigSpec presetMaxRig();
RigSpec presetIvyRig();
RigSpec presetGusRig();
RigSpec presetLeoRig();
RigSpec presetBuilderRig();
RigSpec presetKidRig();
RigSpec presetBabyRig();

/** One animation key on a modular rig. Fields left empty carry on. */
struct RigKey {
  double t = 0;
  double dur = 0.25;
  std::string ease = "inOut";
  double settle = 0.07;

  // Expression & named pose
  std::string face;          // content, grin, smug, shock, nervous, angry, sad, suspicious, wink, happy, spot, wince
  std::string pose;          // stand, relaxed, hipsHands, handOnHip, armsUp, wave, point, shrug, slump, think, strut
  std::optional<vec2> gaze;  // -1..1
  std::optional<double> browL, browR;
  std::string talk;          // "", "calm", "happy", "angry", "shout", "worried", "off"
  bool blink = false;

  // Body & head
  std::optional<double> yaw;   // -1..1 head turn
  std::optional<double> lean;  // degrees
  std::optional<double> tilt;  // degrees
  std::optional<double> pop;   // 0..1 jump/startle bounce
  std::optional<double> squat; // 0..1 knee bend

  // Hand poses & targets (figure units from neck)
  std::optional<HandPose> handPoseL, handPoseR;
  std::optional<vec2> handL, handR;     // local 2D target relative to neck
  std::optional<vec3> gripL, gripR;     // world-space 3D grip target

  // Locomotion
  std::optional<vec3> at;
  bool walk = false;
  double stride = 1.0;
  double strut = 0.0;        // 0 = normal walk, 1 = proud chest-out strut

  // FX
  std::optional<double> sweat;
};

struct RigOpt {
  vec3 at;
  double base = 0.0;     // radians: 0 = +z, PI/2 = +x, PI = -z, -PI/2 = -x
  double turn = 0.72;    // billboard swing toward camera
  bool groundShadow = true;
  int texW = 768;
  int texH = 1024;
};

struct ModularActor {
  ModularActor(RigSpec spec, RigOpt opt = {});
  ~ModularActor();

  N node;
  RigSpec spec;

  ModularActor& key(RigKey k);
  ModularActor& blink(std::vector<double> times);
  void live(World& w);
  void update(double t, World& w);

  struct Impl;
  std::unique_ptr<Impl> impl;
};

}  // namespace studio::rig
