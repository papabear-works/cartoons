// Ep 1: Two Cups Every Morning — Series: "PapaBear's Town"
// Life Lesson: Presence costs nothing; quietly sitting beside someone heals an unspoken ache.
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

std::shared_ptr<World> valleyWorld() {
  auto w = std::make_shared<World>("golden");
  w->sun({0.45, 0.72, -0.75});
  breathe(*w, {.place = "mountains", .time = "golden", .strength = 0.45});
  w->add(subdivision({.fromX = -46.0, .toX = 46.0, .includeMountains = true, .includeGreenery = true}));
  w->nearShadow = {{2.5, 0.8, -5.5}, 18};
  w->farShadow = {{0, 0, -25.0}, 140, 250};
  return w;
}

std::shared_ptr<World> kitchenPourShot() {
  auto w = std::make_shared<World>("office");
  w->sun({0.35, 0.78, -0.8});
  w->add(indoorRoom(w.get(), {.style = RoomStyle::Kitchen, .w = 7.4, .d = 6.4, .h = 3.3, .windowView = true}));
  w->nearShadow = {{0, 1.0, 0}, 12};
  w->farShadow.at = {0, 0, -4};

  // Two warm ceramic mugs resting on dining table top (y = 0.80)
  w->add(coffeeMug({-0.25, 0.80, 0.25}, "#f5efe4"));
  w->add(coffeeMug({0.32, 0.80, 0.25}, "#e2a256"));

  auto arthur = spawnRig(*w, presetArthurRig(), {-1.25, 0.0, 0.85});
  auto max = spawnRig(*w, presetMaxRig(), {1.05, 0.0, 0.90});

  arthur->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .gaze = vec2{0.5, 0.1}, .talk = "calm"})
      .key({.t = 0.2, .dur = 1.8, .ease = "linear", .at = vec3{-0.85, 0.0, 0.85}, .walk = true, .stride = 0.7})
      .key({.t = 2.2, .dur = 0.25, .pose = "think", .face = "sad", .gaze = vec2{0.5, 0.2}})
      .key({.t = 3.8, .dur = 0.15, .talk = "off"})
      .live(*w);
  max->key({.t = 0, .dur = 0, .face = "sad", .pose = "slump", .gaze = vec2{-0.6, 0.1}})
      .key({.t = 2.0, .dur = 0.35, .pose = "think", .face = "sad"})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {0.0, 1.48, 5.25}, .look = vec3{0.0, 1.18, -1.4}, .fov = 66, .creep = 0.12},
  });
  return w;
}

std::shared_ptr<World> walkBenchShot() {
  auto w = valleyWorld();
  auto arthur = spawnRig(*w, presetArthurRig(), {-0.35, WALK_Y, -5.6});

  arthur->key({.t = 0, .dur = 0, .face = "sad", .pose = "relaxed", .yaw = 0.2, .talk = "sad"})
      .key({.t = 0.15, .dur = 3.6, .ease = "linear", .at = vec3{2.05, WALK_Y, -5.6}, .walk = true, .stride = 0.85})
      .key({.t = 3.85, .dur = 0.2, .pose = "relaxed", .face = "sad", .talk = "off"})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {0.8, 2.05, 3.2}, .look = vec3{1.2, 2.2, -16.0}, .fov = 68, .creep = 0.16},
  });
  return w;
}

std::shared_ptr<World> emptyHalfShot() {
  auto w = valleyWorld();
  // Bench seat at {2.9, 0.15, -6.55}, seat height y = 0.616
  w->add(coffeeMug({3.22, 0.616, -6.52}, "#f5efe4"));
  w->add(coffeeMug({2.58, 0.616, -6.52}, "#e2a256"));

  auto arthur = spawnRig(*w, presetArthurRig(), {1.30, WALK_Y, -5.85});
  arthur->key({.t = 0, .dur = 0, .face = "sad", .pose = "relaxed", .gaze = vec2{0.55, 0.15}, .talk = "sad"})
      .key({.t = 0.2, .dur = 1.9, .ease = "linear", .at = vec3{1.90, WALK_Y, -5.85}, .walk = true, .stride = 0.72})
      .key({.t = 2.25, .dur = 0.3, .pose = "slump", .face = "sad"})
      .key({.t = 3.9, .dur = 0.15, .talk = "off"})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {2.55, 1.88, 1.6}, .look = vec3{2.55, 2.22, -14.0}, .fov = 66, .creep = 0.12},
  });
  return w;
}

std::shared_ptr<World> mayaSitsShot() {
  auto w = valleyWorld();
  w->add(coffeeMug({3.22, 0.616, -6.52}, "#f5efe4"));
  w->add(coffeeMug({2.58, 0.616, -6.52}, "#e2a256"));

  auto arthur = spawnRig(*w, presetArthurRig(), {1.85, WALK_Y, -5.9});
  auto maya = spawnRig(*w, presetKidRig(), {4.15, WALK_Y, -5.9});

  maya->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .talk = "calm"})
      .key({.t = 0.1, .dur = 1.8, .ease = "linear", .at = vec3{3.55, WALK_Y, -5.9}, .walk = true, .stride = 0.85})
      .key({.t = 2.0, .dur = 0.25, .ease = "back", .pose = "wave", .face = "happy", .gaze = vec2{-0.7, 0.0}})
      .key({.t = 3.9, .dur = 0.15, .talk = "off"})
      .live(*w);
  arthur->key({.t = 0, .dur = 0, .face = "sad", .pose = "relaxed"})
      .key({.t = 2.1, .dur = 0.35, .ease = "back", .face = "happy", .gaze = vec2{0.6, 0.1}, .pop = 0.25})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {2.75, 1.88, 1.6}, .look = vec3{2.75, 2.22, -14.0}, .fov = 66, .creep = 0.10},
  });
  return w;
}
}  // namespace

RK_SCENE(ep01_two_cups) {
  Film f = joinShots({
      {"kitchen_pour", 4.5, kitchenPourShot},
      {"walk_bench", 4.5, walkBenchShot},
      {"empty_half", 4.5, emptyHalfShot},
      {"maya_sits", 4.5, mayaSitsShot},
  });
  f.captions = {
      {"Every morning, two cups", 0.25, 4.10},
      {"One for someone gone...", 4.75, 8.60},
      {"Love refuses to forget", 9.25, 13.10},
      {"Just showing up heals", 13.75, 17.60},
  };
  return f;
}
