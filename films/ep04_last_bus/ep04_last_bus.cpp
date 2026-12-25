// Ep 4: The Midnight Bus Stop — Series: "PapaBear's Town"
// Life Lesson: Kindness you plant in quiet seasons blooms into shelter when your own storm hits.
#include "../../environments/town_env.h"
#include "../../rigs/series_cast.h"
using namespace rk;
using namespace studio::env;
using namespace studio::rig;
using namespace studio::cast;

namespace {
std::shared_ptr<ModularActor> spawnRig(World& w, RigSpec s, vec3 at) {
  auto a = w.keep(std::make_shared<ModularActor>(std::move(s), RigOpt{.at = at, .base = PI}));
  w.add(a->node);
  return a;
}

std::shared_ptr<World> nightTown() {
  auto w = std::make_shared<World>("street");
  w->sun({-0.35, 0.65, -0.65});
  breathe(*w, {.place = "mountains", .time = "night", .weather = "foggy", .strength = 0.65});
  w->add(subdivision({.fromX = -46.0, .toX = 46.0, .includeMountains = true, .includeGreenery = true}));
  w->nearShadow = {{0, 1.0, -5.0}, 20};
  w->farShadow = {{0, 0, -25.0}, 140, 250};
  return w;
}

std::shared_ptr<World> docArriveShot() {
  auto w = nightTown();
  w->lamps.push_back({{-15.0, 2.6, -3.5}, hex("#ffe2a4"), 1.8, 12.0});
  w->add(medicineTote({-15.0, WALK_Y, -5.45}, 0.15));

  auto sam = spawnRig(*w, presetSamRig(), {-16.15, WALK_Y, -5.85});
  auto evelyn = spawnRig(*w, presetEvelynRig(), {-14.05, WALK_Y, -5.85});

  sam->key({.t = 0, .dur = 0, .face = "wince", .pose = "relaxed", .gaze = vec2{0.6, 0.0}, .talk = "calm"})
      .key({.t = 0.2, .dur = 1.6, .ease = "linear", .at = vec3{-15.55, WALK_Y, -5.85}, .walk = true, .stride = 0.7})
      .key({.t = 2.0, .dur = 0.3, .pose = "point", .face = "content"})
      .key({.t = 3.8, .dur = 0.15, .talk = "off"})
      .live(*w);
  evelyn->key({.t = 0, .dur = 0, .face = "panic", .pose = "think", .gaze = vec2{-0.6, 0.0}})
      .key({.t = 2.1, .dur = 0.35, .face = "sad", .pose = "relaxed"})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {-15.0, 1.62, -1.2}, .look = vec3{-15.0, 1.4, -7.8}, .fov = 68, .creep = 0.12},
  });
  return w;
}

std::shared_ptr<World> nightWalkShot() {
  auto w = nightTown();
  w->lamps.push_back({{2.9, 5.8, -4.8}, hex("#ffdca0"), 2.0, 14.0});

  auto claire = spawnRig(*w, presetClaireRig(), {0.25, WALK_Y, -5.55});
  claire->key({.t = 0, .dur = 0, .face = "tired", .pose = "slump", .sweat = 0.4, .talk = "sad"})
      .key({.t = 0.15, .dur = 3.5, .ease = "linear", .at = vec3{1.75, WALK_Y, -5.55}, .walk = true, .stride = 0.72})
      .key({.t = 3.9, .dur = 0.15, .talk = "off"})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {1.2, 1.65, -0.8}, .look = vec3{1.2, 1.5, -8.0}, .fov = 66, .creep = 0.16},
  });
  return w;
}

std::shared_ptr<World> streetlampShot() {
  auto w = nightTown();
  w->lamps.push_back({{2.9, 5.8, -4.8}, hex("#ffe4aa"), 2.2, 16.0});

  auto max = spawnRig(*w, presetMaxRig(), {1.50, WALK_Y, -5.8});
  auto ivy = spawnRig(*w, presetIvyRig(), {3.90, WALK_Y, -5.8});

  max->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed", .talk = "happy"})
      .key({.t = 0.2, .dur = 1.6, .ease = "linear", .at = vec3{2.05, WALK_Y, -5.8}, .walk = true, .stride = 0.75})
      .key({.t = 2.0, .dur = 0.3, .pose = "wave", .face = "cheerful"})
      .key({.t = 3.8, .dur = 0.15, .talk = "off"})
      .live(*w);
  ivy->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed"})
      .key({.t = 1.8, .dur = 0.3, .ease = "back", .face = "cheerful", .pose = "armsUp", .pop = 0.25})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {2.9, 1.62, -1.1}, .look = vec3{2.9, 1.45, -7.8}, .fov = 68, .creep = 0.12},
  });
  return w;
}

std::shared_ptr<World> townWaitsShot() {
  auto w = nightTown();
  w->lamps.push_back({{2.9, 5.8, -4.8}, hex("#ffe6b2"), 2.4, 16.0});

  auto claire = spawnRig(*w, presetClaireRig(), {1.65, WALK_Y, -5.85});
  auto max = spawnRig(*w, presetMaxRig(), {2.90, WALK_Y, -5.95});
  auto evelyn = spawnRig(*w, presetEvelynRig(), {4.15, WALK_Y, -5.85});

  claire->key({.t = 0, .dur = 0, .face = "sad", .pose = "think"})
      .key({.t = 1.9, .dur = 0.3, .ease = "back", .face = "happy", .pop = 0.35})
      .live(*w);
  max->key({.t = 0, .dur = 0, .face = "cheerful", .pose = "handOnHip", .talk = "sad"})
      .key({.t = 3.8, .dur = 0.15, .talk = "off"})
      .live(*w);
  evelyn->key({.t = 0, .dur = 0, .face = "happy", .pose = "wave", .gaze = vec2{-0.6, 0.0}}).live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {2.9, 1.68, -0.5}, .look = vec3{2.9, 1.42, -8.5}, .fov = 70, .creep = 0.10},
  });
  return w;
}
}  // namespace

RK_SCENE(ep04_last_bus) {
  Film f = joinShots({
      {"doc_arrive", 4.5, docArriveShot},
      {"night_walk", 4.5, nightWalkShot},
      {"streetlamp", 4.5, streetlampShot},
      {"town_waits", 4.5, townWaitsShot},
  });
  f.captions = {
      {"Arthur fell gravely ill", 0.25, 4.10},
      {"Missed the midnight bus", 4.75, 8.60},
      {"Waiting by the lamppost", 9.25, 13.10},
      {"Kindness returns to you", 13.75, 17.60},
  };
  return f;
}
