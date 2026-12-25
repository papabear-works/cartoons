// rig_showcase.cpp — Visual verification of the modular 2.5D character rig customization library.
// Showcases: full reference presets, improved hands/poses, shoulders/sleeves, pants/shorts/skirt/cargo/joggers, and shoe styles.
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

// ------------------------------------------------------------------ shot 1: full lineup
std::shared_ptr<World> lineupShot() {
  auto w = street();
  auto a1 = spawn(*w, presetMaxRig(), {CX - 1.56, WALK_Y, CZ + 0.5});
  auto a2 = spawn(*w, presetIvyRig(), {CX - 0.78, WALK_Y, CZ + 0.35});
  auto a3 = spawn(*w, presetBuilderRig(), {CX, WALK_Y, CZ + 0.55});
  auto a4 = spawn(*w, presetLeoRig(), {CX + 0.78, WALK_Y, CZ + 0.35});
  auto a5 = spawn(*w, presetGusRig(), {CX + 1.56, WALK_Y, CZ + 0.5});

  a1->key({.t = 0, .dur = 0, .face = "grin", .handPoseL = HandPose::ThumbsUp, .handPoseR = HandPose::Point, .handL = vec2{-115, 70}, .handR = vec2{120, 45}}).live(*w);
  a2->key({.t = 0, .dur = 0, .face = "smug", .handPoseL = HandPose::Peace, .handPoseR = HandPose::Relaxed, .handL = vec2{-105, 55}}).live(*w);
  a3->key({.t = 0, .dur = 0, .face = "happy", .handPoseL = HandPose::Open, .handPoseR = HandPose::Fist, .handL = vec2{-130, 35}, .handR = vec2{120, 85}}).live(*w);
  a4->key({.t = 0, .dur = 0, .face = "cheerful", .handPoseL = HandPose::Wave, .handPoseR = HandPose::Relaxed, .handL = vec2{-115, 10}}).live(*w);
  a5->key({.t = 0, .dur = 0, .face = "content", .handPoseL = HandPose::Grip, .handPoseR = HandPose::Open, .handR = vec2{115, 95}}).live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {CX, 1.38, -10.35}, .look = vec3{CX, 1.12, CZ}, .fov = 76, .creep = 0.06},
  });
  return w;
}

// ------------------------------------------------------------------ shot 2: hands & shoulders close-up
std::shared_ptr<World> handsCloseShot() {
  auto w = street();
  auto b = spawn(*w, presetBuilderRig(), {CX - 0.55, WALK_Y, CZ});
  auto i = spawn(*w, presetIvyRig(), {CX + 0.55, WALK_Y, CZ});

  b->key({.t = 0, .dur = 0, .face = "grin", .handPoseL = HandPose::Open, .handPoseR = HandPose::Point, .handL = vec2{-118, 28}, .handR = vec2{122, 40}})
      .key({.t = 1.2, .dur = 0.2, .handPoseL = HandPose::ThumbsUp, .handPoseR = HandPose::Peace, .handL = vec2{-110, 48}, .handR = vec2{116, 22}})
      .live(*w);
  i->key({.t = 0, .dur = 0, .face = "wink", .handPoseL = HandPose::Peace, .handPoseR = HandPose::Wave, .handL = vec2{-102, 24}, .handR = vec2{106, 24}})
      .key({.t = 1.2, .dur = 0.2, .handPoseL = HandPose::Grip, .handPoseR = HandPose::Open, .handL = vec2{-96, 65}, .handR = vec2{112, 34}})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {CX, 1.48, CZ - 3.25}, .look = vec3{CX, 1.35, CZ}, .fov = 68, .creep = 0.1},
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

// ------------------------------------------------------------------ shot 4: walk cycle & 2.5D feel
std::shared_ptr<World> walkMotionShot() {
  auto w = street();
  auto b = spawn(*w, presetBuilderRig(), {CX - 0.4, WALK_Y, CZ});
  auto l = spawn(*w, presetLeoRig(), {CX + 0.65, WALK_Y, CZ - 0.1});

  b->key({.t = 0, .dur = 0, .face = "grin", .at = vec3{CX - 0.4, WALK_Y, CZ}})
      .key({.t = 0.01, .dur = 2.9, .at = vec3{CX - 0.4, WALK_Y, CZ}, .walk = true, .stride = 1.0, .handPoseL = HandPose::Open, .handPoseR = HandPose::Open})
      .live(*w);
  l->key({.t = 0, .dur = 0, .face = "happy", .at = vec3{CX + 0.65, WALK_Y, CZ - 0.1}})
      .key({.t = 0.01, .dur = 2.9, .at = vec3{CX + 0.65, WALK_Y, CZ - 0.1}, .walk = true, .stride = 1.2, .handPoseL = HandPose::Wave, .handPoseR = HandPose::Relaxed})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {CX + 0.2, 1.38, CZ - 3.65}, .look = vec3{CX + 0.1, 1.15, CZ}, .fov = 68, .creep = 0.12},
  });
  return w;
}
}  // namespace

RK_SCENE(rig_showcase) {
  Film f = joinShots({
      {"lineup", 3.0, lineupShot},
      {"hands_close", 3.0, handsCloseShot},
      {"lower_shoes", 3.0, lowerShoesShot},
      {"walk_motion", 3.0, walkMotionShot},
  });
  f.captions = {
      {"Modular", 0.15, 0.95}, {"2.5D rigs!", 0.95, 2.25},
      {"New hands", 3.15, 4.05}, {"& poses", 4.05, 5.25},
      {"Pants, shorts", 6.15, 7.25}, {"& shoes", 7.25, 8.45},
      {"2-bone IK", 9.15, 10.25}, {"walk cycle", 10.25, 11.45},
  };
  return f;
}
