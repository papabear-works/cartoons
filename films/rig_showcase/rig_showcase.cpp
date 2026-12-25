// rig_showcase.cpp — Visual verification & golden parity test of modular 2.5D character rigs.
// Shot 0 (golden_compare): kit::Actor("max") side-by-side with ModularActor(presetMaxRig()) at close range!
#include "../../rigs/custom_rig.h"
using namespace rk;
using namespace studio::rig;

namespace {
constexpr double CX = -1.5, CZ = -6.8;

std::shared_ptr<World> street() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.45, 0.85, -0.75});
  Look& L = w->look;
  L.sky = {"#5f7fce", "#86a0dd", "#c3d3ec"};
  L.clouds = 0.35;
  breathe(*w, {.place = "city", .time = "morning"});
  w->add(cityStreet());
  w->nearShadow = {{CX, 0.6, CZ}, 14};
  w->farShadow.at = {CX - 4, 0, 0};
  return w;
}

std::shared_ptr<ModularActor> spawn(World& w, RigSpec spec, vec3 at) {
  auto a = w.keep(std::make_shared<ModularActor>(std::move(spec), RigOpt{.at = at, .base = PI}));
  w.add(a->node);
  return a;
}

// ------------------------------------------------------------------ shot 0: golden parity compare
std::shared_ptr<World> goldenCompareShot() {
  auto w = street();
  auto refMax = w->keep(std::make_shared<Actor>("max", ActorOpt{.at = {CX - 0.52, WALK_Y, CZ}, .base = PI}));
  w->add(refMax->node);
  refMax->key({.t = 0, .dur = 0, .face = "grin", .pose = "relaxed"}).live(*w);

  auto modMax = spawn(*w, presetMaxRig(), {CX + 0.52, WALK_Y, CZ});
  modMax->key({.t = 0, .dur = 0, .face = "grin", .handPoseL = HandPose::Relaxed, .handPoseR = HandPose::Relaxed}).live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {CX, 1.38, CZ - 3.05}, .look = vec3{CX, 1.15, CZ}, .fov = 68, .creep = 0.08},
  });
  return w;
}

// ------------------------------------------------------------------ shot 1: full lineup
std::shared_ptr<World> lineupShot() {
  auto w = street();
  auto a1 = spawn(*w, presetMaxRig(), {CX - 1.56, WALK_Y, CZ + 0.5});
  auto a2 = spawn(*w, presetIvyRig(), {CX - 0.78, WALK_Y, CZ + 0.35});
  auto a3 = spawn(*w, presetBuilderRig(), {CX, WALK_Y, CZ + 0.55});
  auto a4 = spawn(*w, presetLeoRig(), {CX + 0.78, WALK_Y, CZ + 0.35});
  auto a5 = spawn(*w, presetGusRig(), {CX + 1.56, WALK_Y, CZ + 0.5});

  a1->key({.t = 0, .dur = 0, .face = "grin", .handPoseL = HandPose::ThumbsUp, .handPoseR = HandPose::Point, .handL = vec2{-95, 110}, .handR = vec2{108, 95}}).live(*w);
  a2->key({.t = 0, .dur = 0, .face = "smug", .handPoseL = HandPose::Peace, .handPoseR = HandPose::Relaxed, .handL = vec2{-90, 95}}).live(*w);
  a3->key({.t = 0, .dur = 0, .face = "happy", .handPoseL = HandPose::Open, .handPoseR = HandPose::Fist, .handL = vec2{-110, 75}, .handR = vec2{108, 125}}).live(*w);
  a4->key({.t = 0, .dur = 0, .face = "cheerful", .handPoseL = HandPose::Wave, .handPoseR = HandPose::Relaxed, .handL = vec2{-102, 10}}).live(*w);
  a5->key({.t = 0, .dur = 0, .face = "content", .handPoseL = HandPose::Grip, .handPoseR = HandPose::Open, .handR = vec2{102, 120}}).live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {CX, 1.38, -10.35}, .look = vec3{CX, 1.12, CZ}, .fov = 76, .creep = 0.06},
  });
  return w;
}

// ------------------------------------------------------------------ shot 2: hands & shoulders close-up
std::shared_ptr<World> handsCloseShot() {
  auto w = street();
  auto b = spawn(*w, presetBuilderRig(), {CX - 0.68, WALK_Y, CZ});
  auto i = spawn(*w, presetIvyRig(), {CX + 0.68, WALK_Y, CZ});

  b->key({.t = 0, .dur = 0, .face = "grin", .pose = "shrug"})
      .key({.t = 0.85, .dur = 0.28, .ease = "back", .pose = "armsUp", .face = "happy"})
      .key({.t = 1.9, .dur = 0.28, .ease = "back", .pose = "point", .face = "smug"})
      .live(*w);
  i->key({.t = 0, .dur = 0, .face = "wink", .pose = "wave"})
      .key({.t = 1.1, .dur = 0.28, .ease = "back", .pose = "hipsHands", .face = "smug"})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {CX, 1.38, CZ - 3.65}, .look = vec3{CX, 1.15, CZ}, .fov = 68, .creep = 0.08},
  });
  return w;
}

// ------------------------------------------------------------------ shot 3: lower body & shoes close-up
std::shared_ptr<World> lowerShoesShot() {
  auto w = street();
  auto a1 = spawn(*w, presetMaxRig(), {CX - 1.26, WALK_Y, CZ + 0.5});      // Pants + Sneakers
  auto a2 = spawn(*w, presetIvyRig(), {CX - 0.42, WALK_Y, CZ + 0.5});      // Skirt + Boots
  auto a3 = spawn(*w, presetLeoRig(), {CX + 0.42, WALK_Y, CZ + 0.5});      // Shorts + Sandals
  auto a4 = spawn(*w, presetGusRig(), {CX + 1.26, WALK_Y, CZ + 0.5});      // Cargo + Loafers

  a1->key({.t = 0, .dur = 0, .face = "content"}).live(*w);
  a2->key({.t = 0, .dur = 0, .face = "content"}).live(*w);
  a3->key({.t = 0, .dur = 0, .face = "content"}).live(*w);
  a4->key({.t = 0, .dur = 0, .face = "content"}).live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {CX, 0.78, -10.25}, .look = vec3{CX, 0.62, CZ}, .fov = 74, .creep = 0.06},
  });
  return w;
}

// ------------------------------------------------------------------ shot 4: true walking translation + hipBob + strut + counter-swing
std::shared_ptr<World> walkMotionShot() {
  auto w = street();
  auto b = spawn(*w, presetBuilderRig(), {CX - 1.25, WALK_Y, CZ + 0.35});
  auto l = spawn(*w, presetLeoRig(), {CX + 1.25, WALK_Y, CZ + 0.15});

  b->key({.t = 0, .dur = 0, .face = "grin", .pose = "strut"})
      .key({.t = 0.05, .dur = 2.65, .ease = "linear", .at = vec3{CX - 0.42, WALK_Y, CZ + 0.35}, .walk = true, .stride = 1.0, .strut = 0.85})
      .key({.t = 2.72, .dur = 0.22, .ease = "back", .pose = "point", .face = "smug"})
      .live(*w);
  l->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed"})
      .key({.t = 0.05, .dur = 2.65, .ease = "linear", .at = vec3{CX + 0.42, WALK_Y, CZ + 0.15}, .walk = true, .stride = 1.05})
      .key({.t = 2.72, .dur = 0.22, .ease = "back", .pose = "wave", .face = "grin"})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {CX, 1.38, -10.35}, .look = vec3{CX, 1.15, CZ + 0.25}, .fov = 74, .creep = 0.08},
  });
  return w;
}
// ------------------------------------------------------------------ shot 5: Adult + Kid + Baby proportions & toddler walk
std::shared_ptr<World> kidsBabyShot() {
  auto w = street();
  auto adult = spawn(*w, presetMaxRig(), {CX - 0.85, WALK_Y, CZ + 0.1});
  auto kid = spawn(*w, presetKidRig(), {CX + 0.05, WALK_Y, CZ + 0.1});
  auto baby = spawn(*w, presetBabyRig(), {CX + 1.05, WALK_Y, CZ + 0.2});

  adult->key({.t = 0, .dur = 0, .face = "grin", .pose = "handOnHip"})
      .key({.t = 0.15, .dur = 0, .talk = "happy"})
      .key({.t = 2.15, .dur = 0.1, .talk = "off", .face = "happy"})
      .live(*w);
  kid->key({.t = 0, .dur = 0, .face = "grin", .pose = "wave"})
      .key({.t = 1.4, .dur = 0.25, .ease = "back", .pose = "armsUp", .face = "happy"})
      .live(*w);
  baby->key({.t = 0, .dur = 0, .face = "happy", .pose = "armsUp"})
      .key({.t = 0.15, .dur = 2.4, .ease = "linear", .at = vec3{CX + 0.65, WALK_Y, CZ + 0.2}, .walk = true, .stride = 0.75})
      .key({.t = 2.6, .dur = 0.2, .ease = "back", .pose = "relaxed", .pop = 0.5})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {CX + 0.05, 1.25, CZ - 3.65}, .look = vec3{CX + 0.05, 0.95, CZ + 0.15}, .fov = 68, .creep = 0.08},
  });
  return w;
}
}  // namespace

RK_SCENE(rig_showcase) {
  Film f = joinShots({
      {"golden_compare", 2.5, goldenCompareShot},
      {"lineup", 3.0, lineupShot},
      {"hands_close", 3.0, handsCloseShot},
      {"lower_shoes", 3.0, lowerShoesShot},
      {"walk_motion", 3.0, walkMotionShot},
      {"kids_baby", 3.0, kidsBabyShot},
  });
  f.captions = {
      {"Engine vs", 0.15, 1.05}, {"Modular Rig", 1.05, 2.25},
      {"5 presets", 2.65, 3.65}, {"2.5D style", 3.65, 5.10},
      {"2-pass hands", 5.65, 6.80}, {"& curves", 6.80, 8.10},
      {"Pants, shorts", 8.65, 9.75}, {"& shoes", 9.75, 11.10},
      {"Smooth IK", 11.65, 12.85}, {"walk cycle", 12.85, 14.10},
      {"Adults, kids", 14.65, 15.85}, {"& babies!", 15.85, 17.20},
  };
  return f;
}
