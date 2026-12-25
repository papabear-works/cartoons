// Ep 5: The Bench in Spring (Series Finale) — Series: "PapaBear's Town"
// Life Lesson: Home isn't built of bricks — it's every small moment we choose to show up.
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

std::shared_ptr<World> springValley() {
  auto w = std::make_shared<World>("country");
  w->look.clouds = 0.45;
  w->sun({0.45, 0.85, -0.65});
  breathe(*w, {.place = "mountains", .time = "morning", .strength = 0.4});
  w->add(subdivision({.fromX = -46.0, .toX = 46.0, .includeMountains = true, .includeGreenery = true}));
  w->nearShadow = {{2.9, 0.8, -5.8}, 18};
  w->farShadow = {{0, 0, -25.0}, 140, 250};
  return w;
}

std::shared_ptr<World> quietBenchShot() {
  auto w = springValley();
  w->add(carvedSparrow({2.9, 0.616, -6.52}, 1.7, 0.25));

  auto claire = spawnRig(*w, presetClaireRig(), {1.45, WALK_Y, -5.9});
  auto maya = spawnRig(*w, presetKidRig(), {3.95, WALK_Y, -5.9});

  claire->key({.t = 0, .dur = 0, .face = "sad", .pose = "relaxed", .gaze = vec2{0.4, 0.2}, .talk = "sad"})
      .key({.t = 0.2, .dur = 1.6, .ease = "linear", .at = vec3{1.85, WALK_Y, -5.9}, .walk = true, .stride = 0.7})
      .key({.t = 2.0, .dur = 0.3, .pose = "think", .face = "sad"})
      .key({.t = 3.8, .dur = 0.15, .talk = "off"})
      .live(*w);
  maya->key({.t = 0, .dur = 0, .face = "sad", .pose = "slump", .gaze = vec2{-0.5, 0.2}}).live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {2.85, 1.85, -0.6}, .look = vec3{2.85, 1.9, -12.0}, .fov = 68, .creep = 0.12},
  });
  return w;
}

std::shared_ptr<World> slowStepsShot() {
  auto w = springValley();
  auto arthur = spawnRig(*w, presetArthurRig(), {0.2, WALK_Y, -5.7});
  auto max = spawnRig(*w, presetMaxRig(), {-0.9, WALK_Y, -5.9});
  auto maya = spawnRig(*w, presetKidRig(), {3.45, WALK_Y, -5.6});

  arthur->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed"})
      .key({.t = 0.15, .dur = 3.5, .ease = "linear", .at = vec3{2.1, WALK_Y, -5.7}, .walk = true, .stride = 0.72})
      .live(*w);
  max->key({.t = 0, .dur = 0, .face = "cheerful", .pose = "relaxed"})
      .key({.t = 0.15, .dur = 3.5, .ease = "linear", .at = vec3{1.05, WALK_Y, -5.9}, .walk = true, .stride = 0.72})
      .live(*w);
  maya->key({.t = 0, .dur = 0, .face = "laugh", .pose = "armsUp", .pop = 0.6, .talk = "happy"})
      .key({.t = 3.8, .dur = 0.15, .talk = "off"})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {1.8, 1.75, 0.2}, .look = vec3{2.0, 2.0, -14.0}, .fov = 70, .creep = 0.16},
  });
  return w;
}

std::shared_ptr<World> sixCupsShot() {
  auto w = springValley();
  // Row of warm cups celebrating across the park bench
  for (int i = 0; i < 4; i++) {
    w->add(coffeeMug({2.30 + i * 0.40, 0.616, -6.52}, (i % 2 == 0) ? "#f5efe4" : "#e2a256"));
  }
  auto maya = spawnRig(*w, presetKidRig(), {2.25, WALK_Y, -5.65});
  auto toby = spawnRig(*w, presetBabyRig(), {3.15, WALK_Y, -5.60});
  auto evelyn = spawnRig(*w, presetEvelynRig(), {4.05, WALK_Y, -5.75});

  maya->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .talk = "happy"})
      .key({.t = 1.1, .dur = 0.35, .ease = "back", .face = "laugh", .pose = "armsUp", .pop = 0.35})
      .key({.t = 3.8, .dur = 0.15, .talk = "off"})
      .live(*w);
  toby->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed"})
      .key({.t = 1.4, .dur = 0.35, .ease = "back", .pose = "armsUp", .pop = 0.5})
      .live(*w);
  evelyn->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed"})
      .key({.t = 1.2, .dur = 0.35, .pose = "wave", .face = "happy"})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {3.15, 1.55, -1.0}, .look = vec3{3.15, 1.35, -7.8}, .fov = 68, .creep = 0.12},
  });
  return w;
}

std::shared_ptr<World> mountainHomeShot() {
  auto w = springValley();
  for (int i = 0; i < 4; i++) {
    w->add(coffeeMug({2.30 + i * 0.40, 0.616, -6.52}, (i % 2 == 0) ? "#f5efe4" : "#e2a256"));
  }

  auto claire = spawnRig(*w, presetClaireRig(), {0.95, WALK_Y, -5.85});
  auto arthur = spawnRig(*w, presetArthurRig(), {2.05, WALK_Y, -5.75});
  auto maya = spawnRig(*w, presetKidRig(), {3.00, WALK_Y, -5.65});
  auto toby = spawnRig(*w, presetBabyRig(), {3.75, WALK_Y, -5.55});
  auto max = spawnRig(*w, presetMaxRig(), {4.65, WALK_Y, -5.85});

  claire->key({.t = 0, .dur = 0, .face = "content", .pose = "handOnHip"})
      .key({.t = 1.2, .dur = 0.3, .face = "happy", .pose = "wave"})
      .live(*w);
  arthur->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .talk = "happy"})
      .key({.t = 1.0, .dur = 0.3, .ease = "back", .face = "happy", .pose = "wave", .pop = 0.25})
      .key({.t = 3.9, .dur = 0.15, .talk = "off"})
      .live(*w);
  maya->key({.t = 0, .dur = 0, .face = "laugh", .pose = "armsUp"}).live(*w);
  toby->key({.t = 0, .dur = 0, .face = "happy", .pose = "armsUp"}).live(*w);
  max->key({.t = 0, .dur = 0, .face = "grin", .pose = "wave"}).live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {2.85, 2.05, 1.4}, .look = vec3{2.85, 2.6, -18.0}, .fov = 74, .creep = 0.14},
  });
  return w;
}
}  // namespace

RK_SCENE(ep05_bench_blooms) {
  Film f = joinShots({
      {"quiet_bench", 4.5, quietBenchShot},
      {"slow_steps", 4.5, slowStepsShot},
      {"six_cups", 4.5, sixCupsShot},
      {"mountain_home", 4.5, mountainHomeShot},
  });
  f.captions = {
      {"The bench stood empty", 0.25, 4.10},
      {"Slow steps up the hill", 4.75, 8.60},
      {"Six warm cups waiting", 9.25, 13.10},
      {"Home is who shows up", 13.75, 17.60},
  };
  return f;
}
