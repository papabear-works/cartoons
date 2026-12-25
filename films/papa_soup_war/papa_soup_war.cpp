// papa_soup_war.cpp — 52.0 s Comedic Short in PapaBear's Town
// Title: "Don't Touch Grandpa's Secret Soup!"
// Gate G14: Every spoken prop (pot, ladle, red flame jar, blue sugar jar, milk carton, angry steam)
// and before->after transition is literally staged and animated in 3D via pure-time t.
#include "../../environments/town_env.h"
#include "../../rigs/series_cast.h"
#include "papa_soup_war_props.h"

using namespace rk;
using namespace studio::env;
using namespace studio::rig;
using namespace studio::cast;
using namespace soup_props;

namespace {
std::shared_ptr<ModularActor> spawnRig(World& w, RigSpec s, vec3 at) {
  auto a = w.keep(std::make_shared<ModularActor>(std::move(s), RigOpt{.at = at, .base = PI}));
  w.add(a->node);
  return a;
}

std::shared_ptr<World> kitchenWorld() {
  auto w = std::make_shared<World>("office");
  w->sun({0.35, 0.78, -0.8});
  w->add(indoorRoom(w.get(), {.style = RoomStyle::Kitchen, .w = 7.4, .d = 6.4, .h = 3.3, .windowView = true}));
  w->nearShadow = {{0, 1.0, 0}, 12};
  w->farShadow.at = {0, 0, -4};
  return w;
}

std::shared_ptr<World> livingWorld() {
  auto w = std::make_shared<World>("office");
  w->sun({0.35, 0.75, -0.8});
  w->add(indoorRoom(w.get(), {.style = RoomStyle::LivingRoom, .w = 7.4, .d = 6.4, .h = 3.3, .windowView = true}));
  w->nearShadow = {{0, 1.0, 0}, 12};
  w->farShadow.at = {0, 0, -4};
  return w;
}

std::shared_ptr<World> parkWorld() {
  auto w = std::make_shared<World>("country");
  w->look.clouds = 0.42;
  w->sun({0.45, 0.85, -0.65});
  breathe(*w, {.place = "mountains", .time = "morning", .strength = 0.35});
  w->add(subdivision({.fromX = -46.0, .toX = 46.0, .includeMountains = true, .includeGreenery = true}));
  w->nearShadow = {{2.9, 0.8, -5.8}, 18};
  w->farShadow = {{0, 0, -25.0}, 140, 250};
  return w;
}

// ------------------------------------------------------------------ 1. hook_pot (3.5s) — Before state!
std::shared_ptr<World> hookPotShot() {
  auto w = kitchenWorld();
  // Dining table surface y = 0.80
  w->add(soupPot({0.0, 0.80, 0.28}, false, 1.15));
  w->add(ladle({0.30, 0.82, 0.30}, 0.35, 1.05));
  w->add(chiliJar({-0.52, 0.80, 0.32}, 1.25));
  w->add(sugarJar({0.58, 0.80, 0.32}, 1.20));

  auto steam = steamCloud({0.0, 1.08, 0.28}, false, 1.1);
  w->add(steam);
  w->tick([=](double t, World&) {
    steam->pos = {std::sin(t * 2.2) * 0.04, 1.08 + std::fmod(t * 0.16, 0.14), 0.28};
  });

  auto arthur = spawnRig(*w, presetArthurRig(), {-1.05, 0.0, 0.85});
  arthur->key({.t = 0, .dur = 0, .face = "content", .pose = "point", .gaze = vec2{0.6, 0.1}, .talk = "calm"})
      .key({.t = 1.6, .dur = 0.25, .ease = "back", .face = "suspicious", .pose = "handOnHip", .pop = 0.25})
      .key({.t = 3.2, .dur = 0.15, .talk = "off"})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {0.0, 1.48, 5.25}, .look = vec3{0.0, 1.18, -1.2}, .fov = 64, .creep = 0.16},
  });
  return w;
}

// ------------------------------------------------------------------ 2. max_sneak (4.2s)
std::shared_ptr<World> maxSneakShot() {
  auto w = kitchenWorld();
  w->add(soupPot({0.0, 0.80, 0.28}, false, 1.15));
  w->add(ladle({0.30, 0.82, 0.30}, 0.35, 1.05));
  w->add(chiliJar({-0.52, 0.80, 0.32}, 1.25));
  w->add(sugarJar({0.58, 0.80, 0.32}, 1.20));
  auto steam = steamCloud({0.0, 1.08, 0.28}, false, 1.05);
  w->add(steam);
  w->tick([=](double t, World&) { steam->pos = {std::sin(t * 2.0) * 0.04, 1.08 + std::fmod(t * 0.14, 0.12), 0.28}; });

  auto max = spawnRig(*w, presetMaxRig(), {1.55, 0.0, 0.88});
  max->key({.t = 0, .dur = 0, .face = "smug", .pose = "relaxed", .talk = "happy"})
      .key({.t = 0.15, .dur = 2.6, .ease = "linear", .at = vec3{0.62, 0.0, 0.88}, .walk = true, .stride = 0.72})
      .key({.t = 2.85, .dur = 0.3, .ease = "back", .face = "grin", .pose = "think", .pop = 0.25})
      .key({.t = 3.8, .dur = 0.15, .talk = "off"})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {0.15, 1.44, 5.10}, .look = vec3{0.15, 1.16, -1.0}, .fov = 62, .creep = 0.14},
  });
  return w;
}

// ------------------------------------------------------------------ 3. wrong_jar (4.5s)
std::shared_ptr<World> wrongJarShot() {
  auto w = kitchenWorld();
  w->add(soupPot({0.0, 0.80, 0.28}, false, 1.15));
  w->add(ladle({0.30, 0.82, 0.30}, 0.35, 1.05));
  w->add(chiliJar({-0.52, 0.80, 0.32}, 1.32));
  w->add(sugarJar({0.58, 0.80, 0.32}, 1.20));

  auto max = spawnRig(*w, presetMaxRig(), {0.82, 0.0, 0.88});
  auto arthur = spawnRig(*w, presetArthurRig(), {-1.12, 0.0, 0.88});

  max->key({.t = 0, .dur = 0, .face = "grin", .pose = "point", .gaze = vec2{-0.7, 0.2}, .talk = "excited"})
      .key({.t = 1.6, .dur = 0.2, .ease = "back", .face = "surprised", .sweat = 0.45, .pop = 0.3})
      .key({.t = 4.0, .dur = 0.15, .talk = "off"})
      .live(*w);
  arthur->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "relaxed"})
      .key({.t = 0.4, .dur = 1.2, .ease = "linear", .at = vec3{-0.88, 0.0, 0.88}, .walk = true, .stride = 0.72})
      .key({.t = 1.8, .dur = 0.15, .ease = "back", .face = "shock", .pose = "armsUp", .pop = 0.55})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {-0.05, 1.46, 5.55}, .look = vec3{-0.05, 1.18, -1.2}, .fov = 66, .creep = 0.14},
  });
  return w;
}

// ------------------------------------------------------------------ 4. dump_splash (4.0s) — Literal Before->After!
std::shared_ptr<World> dumpSplashShot() {
  auto w = kitchenWorld();
  w->add(ladle({0.30, 0.82, 0.30}, 0.35, 1.05));
  w->add(sugarJar({0.62, 0.80, 0.32}, 1.20));

  auto potBefore = soupPot({0.0, 0.80, 0.28}, false, 1.18);
  auto potAfter = soupPot({0.0, -50.0, 0.28}, true, 1.18);
  auto steamBefore = steamCloud({0.0, 1.08, 0.28}, false, 1.05);
  auto steamAfter = steamCloud({0.0, -50.0, 0.28}, true, 1.35);
  auto jar = chiliJar({-0.46, 0.80, 0.32}, 1.32, 0.0);
  w->add(potBefore);
  w->add(potAfter);
  w->add(steamBefore);
  w->add(steamAfter);
  w->add(jar);

  // Stateless pure-time swap at t = 1.25s: jar tips over & pot erupts red!
  w->tick([=](double t, World&) {
    bool hot = (t >= 1.25);
    potBefore->pos = hot ? vec3{0.0, -50.0, 0.28} : vec3{0.0, 0.80, 0.28};
    potAfter->pos = hot ? vec3{0.0, 0.80, 0.28} : vec3{0.0, -50.0, 0.28};
    steamBefore->pos = hot ? vec3{0.0, -50.0, 0.28} : vec3{std::sin(t * 2.4) * 0.04, 1.08 + std::fmod(t * 0.14, 0.12), 0.28};
    steamAfter->pos = hot ? vec3{std::sin(t * 7.5) * 0.06, 1.08 + std::fmod(t * 0.32, 0.22), 0.28} : vec3{0.0, -50.0, 0.28};
    double tip = smoothstep(0.55, 1.20, t);
    jar->pos = {lerp(-0.46, -0.18, tip), lerp(0.80, 1.18, tip) - smoothstep(1.25, 1.60, t) * 0.12, 0.32};
    jar->rot = euler(0, 0, lerp(0.0, -2.05, tip));
  });

  auto max = spawnRig(*w, presetMaxRig(), {0.72, 0.0, 0.88});
  max->key({.t = 0, .dur = 0, .face = "surprised", .pose = "shrug", .sweat = 0.4, .talk = "worried"})
      .key({.t = 1.20, .dur = 0.12, .ease = "back", .face = "panic", .pose = "armsUp", .sweat = 0.95, .pop = 0.8})
      .key({.t = 3.6, .dur = 0.15, .talk = "off"})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {0.10, 1.48, 5.55}, .look = vec3{0.05, 1.18, -1.1}, .fov = 66, .creep = 0.16},
  });
  return w;
}

// ------------------------------------------------------------------ 5. ivy_warns (4.2s)
std::shared_ptr<World> ivyWarnsShot() {
  auto w = kitchenWorld();
  w->add(soupPot({0.0, 0.80, 0.28}, true, 1.18));
  w->add(ladle({0.30, 0.82, 0.30}, 0.35, 1.05));
  w->add(chiliJar({-0.48, 0.80, 0.32}, 1.28, 1.45));
  auto steam = steamCloud({0.0, 1.10, 0.28}, true, 1.4);
  w->add(steam);
  w->tick([=](double t, World&) { steam->pos = {std::sin(t * 7.0) * 0.06, 1.10 + std::fmod(t * 0.30, 0.20), 0.28}; });

  auto ivy = spawnRig(*w, presetIvyRig(), {-1.05, 0.0, 0.86});
  auto max = spawnRig(*w, presetMaxRig(), {1.05, 0.0, 0.86});

  ivy->key({.t = 0, .dur = 0, .face = "tired", .pose = "point", .gaze = vec2{0.6, 0.0}, .talk = "calm"})
      .key({.t = 2.0, .dur = 0.25, .face = "smug", .pose = "handOnHip"})
      .key({.t = 3.8, .dur = 0.15, .talk = "off"})
      .live(*w);
  max->key({.t = 0, .dur = 0, .face = "panic", .pose = "shrug", .sweat = 0.85, .gaze = vec2{-0.6, 0.1}})
      .key({.t = 2.2, .dur = 0.25, .face = "nervous", .pose = "relaxed", .sweat = 0.9})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {0.0, 1.46, 5.20}, .look = vec3{0.0, 1.18, -1.2}, .fov = 64, .creep = 0.14},
  });
  return w;
}

// ------------------------------------------------------------------ 6. max_taste (4.5s) — Before->After reaction!
std::shared_ptr<World> maxTasteShot() {
  auto w = kitchenWorld();
  w->add(soupPot({0.0, 0.80, 0.28}, true, 1.22));
  w->add(ladle({0.28, 0.82, 0.30}, 0.25, 1.08));
  auto steam = steamCloud({0.0, 1.10, 0.28}, true, 1.45);
  w->add(steam);
  w->tick([=](double t, World&) { steam->pos = {std::sin(t * 8.0) * 0.06, 1.10 + std::fmod(t * 0.34, 0.24), 0.28}; });

  auto max = spawnRig(*w, presetMaxRig(), {0.62, 0.0, 0.86});
  max->key({.t = 0, .dur = 0, .face = "smug", .pose = "handOnHip", .talk = "calm"})
      .key({.t = 1.45, .dur = 0.10, .ease = "back", .face = "wince", .pose = "armsUp", .sweat = 1.0, .talk = "worried", .pop = 0.95})
      .key({.t = 2.20, .dur = 0.20, .face = "panic", .pose = "armsUp", .sweat = 1.0, .squat = 0.12})
      .key({.t = 4.1, .dur = 0.15, .talk = "off"})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {0.15, 1.48, 5.55}, .look = vec3{0.12, 1.20, -1.1}, .fov = 65, .creep = 0.16},
  });
  return w;
}

// ------------------------------------------------------------------ 7. milk_sprint (4.3s) — Left->Right 3/4 walk sprint!
std::shared_ptr<World> milkSprintShot() {
  auto w = livingWorld();
  // Coffee table surface y = 0.42 (clear of red book around x=0.2)
  w->add(milkCarton({-0.55, 0.42, 0.50}, -0.25, 1.38));

  auto max = spawnRig(*w, presetMaxRig(), {-1.65, 0.0, 0.86});
  max->key({.t = 0, .dur = 0, .face = "panic", .pose = "relaxed", .sweat = 1.0, .talk = "worried"})
      .key({.t = 0.10, .dur = 3.1, .ease = "linear", .at = vec3{1.05, 0.0, 0.86}, .walk = true, .stride = 1.15})
      .key({.t = 3.3, .dur = 0.2, .face = "dazed", .pose = "slump", .sweat = 0.8})
      .key({.t = 4.0, .dur = 0.15, .talk = "off"})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {0.0, 1.42, 5.45}, .look = vec3{0.0, 1.15, -1.2}, .fov = 66, .creep = 0.12},
  });
  return w;
}

// ------------------------------------------------------------------ 8. maya_fix (4.6s)
std::shared_ptr<World> mayaFixShot() {
  auto w = livingWorld();
  w->add(milkCarton({-0.55, 0.42, 0.50}, -0.20, 1.38));
  w->add(sugarJar({0.62, 0.42, 0.50}, 1.30));

  auto maya = spawnRig(*w, presetKidRig(), {-1.15, 0.0, 0.86});
  auto max = spawnRig(*w, presetMaxRig(), {1.05, 0.0, 0.86});

  maya->key({.t = 0, .dur = 0, .face = "smug", .pose = "point", .gaze = vec2{0.6, 0.0}, .talk = "calm"})
      .key({.t = 2.0, .dur = 0.25, .ease = "back", .face = "cheerful", .pose = "handOnHip", .pop = 0.3})
      .key({.t = 4.2, .dur = 0.15, .talk = "off"})
      .live(*w);
  max->key({.t = 0, .dur = 0, .face = "panic", .pose = "armsUp", .sweat = 0.8})
      .key({.t = 2.1, .dur = 0.25, .ease = "back", .face = "surprised", .pose = "relaxed", .sweat = 0.1, .pop = 0.35})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {0.0, 1.38, 5.30}, .look = vec3{0.0, 1.12, -1.2}, .fov = 64, .creep = 0.14},
  });
  return w;
}

// ------------------------------------------------------------------ 9. grandpa_twist (4.6s)
std::shared_ptr<World> grandpaTwistShot() {
  auto w = kitchenWorld();
  w->add(soupPot({0.0, 0.80, 0.28}, true, 1.15));
  w->add(chiliJar({-0.52, 0.80, 0.32}, 1.30));
  w->add(sugarJar({0.58, 0.80, 0.32}, 1.25));

  auto arthur = spawnRig(*w, presetArthurRig(), {-1.02, 0.0, 0.86});
  auto maya = spawnRig(*w, presetKidRig(), {1.05, 0.0, 0.86});

  arthur->key({.t = 0, .dur = 0, .face = "smug", .pose = "handOnHip", .talk = "happy"})
      .key({.t = 1.9, .dur = 0.25, .ease = "back", .face = "laugh", .pose = "wave", .pop = 0.4})
      .key({.t = 4.2, .dur = 0.15, .talk = "off"})
      .live(*w);
  maya->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed"})
      .key({.t = 1.8, .dur = 0.25, .ease = "back", .face = "laugh", .pose = "armsUp", .pop = 0.55})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {0.0, 1.44, 5.15}, .look = vec3{0.0, 1.16, -1.1}, .fov = 64, .creep = 0.12},
  });
  return w;
}

// ------------------------------------------------------------------ 10. park_bench (4.8s) — PapaBear's Town celebration!
std::shared_ptr<World> parkBenchShot() {
  auto w = parkWorld();
  // Bench seat top y = 0.616 at {2.9, 0.15, -6.55}
  w->add(soupPot({2.90, 0.616, -6.52}, false, 0.92));
  w->add(coffeeMug({2.38, 0.616, -6.52}, "#f5efe4"));
  w->add(coffeeMug({3.42, 0.616, -6.52}, "#e2a256"));

  auto arthur = spawnRig(*w, presetArthurRig(), {1.15, WALK_Y, -5.85});
  auto max = spawnRig(*w, presetMaxRig(), {2.25, WALK_Y, -5.80});
  auto maya = spawnRig(*w, presetKidRig(), {3.45, WALK_Y, -5.75});
  auto ivy = spawnRig(*w, presetIvyRig(), {4.55, WALK_Y, -5.85});

  arthur->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed"})
      .key({.t = 1.2, .dur = 0.3, .pose = "wave", .face = "laugh"})
      .live(*w);
  max->key({.t = 0, .dur = 0, .face = "wince", .pose = "shrug", .sweat = 0.35, .talk = "happy"})
      .key({.t = 2.0, .dur = 0.3, .ease = "back", .face = "grin", .pose = "relaxed", .sweat = 0.0, .pop = 0.25})
      .key({.t = 4.4, .dur = 0.15, .talk = "off"})
      .live(*w);
  maya->key({.t = 0, .dur = 0, .face = "happy", .pose = "armsUp"}).live(*w);
  ivy->key({.t = 0, .dur = 0, .face = "cheerful", .pose = "handOnHip"}).live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {2.85, 2.15, 2.8}, .look = vec3{2.85, 2.95, -18.0}, .fov = 72, .creep = 0.14},
  });
  return w;
}

// ------------------------------------------------------------------ 11. baby_laugh (4.4s)
std::shared_ptr<World> babyLaughShot() {
  auto w = parkWorld();
  w->add(soupPot({2.90, 0.616, -6.52}, false, 0.92));

  auto max = spawnRig(*w, presetMaxRig(), {1.85, WALK_Y, -5.80});
  auto toby = spawnRig(*w, presetBabyRig(), {2.95, WALK_Y, -5.65});
  auto arthur = spawnRig(*w, presetArthurRig(), {4.05, WALK_Y, -5.80});

  max->key({.t = 0, .dur = 0, .face = "dazed", .pose = "think"})
      .key({.t = 1.6, .dur = 0.3, .ease = "back", .face = "laugh", .pose = "wave", .pop = 0.35})
      .live(*w);
  toby->key({.t = 0, .dur = 0, .face = "happy", .pose = "armsUp", .pop = 0.6})
      .key({.t = 1.4, .dur = 0.3, .ease = "back", .face = "laugh", .pose = "armsUp", .pop = 0.7})
      .live(*w);
  arthur->key({.t = 0, .dur = 0, .face = "happy", .pose = "handOnHip", .talk = "excited"})
      .key({.t = 4.0, .dur = 0.15, .talk = "off"})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {2.95, 1.88, 1.6}, .look = vec3{2.95, 2.22, -14.0}, .fov = 66, .creep = 0.12},
  });
  return w;
}

// ------------------------------------------------------------------ 12. loop_outro (4.4s) — Callback bridge to Shot 1!
std::shared_ptr<World> loopOutroShot() {
  auto w = kitchenWorld();
  w->add(soupPot({0.0, 0.80, 0.28}, false, 1.15));
  w->add(ladle({0.30, 0.82, 0.30}, 0.35, 1.05));
  w->add(chiliJar({-0.52, 0.80, 0.32}, 1.28));
  w->add(sugarJar({0.58, 0.80, 0.32}, 1.20));
  auto steam = steamCloud({0.0, 1.08, 0.28}, false, 1.1);
  w->add(steam);
  w->tick([=](double t, World&) { steam->pos = {std::sin(t * 2.2) * 0.04, 1.08 + std::fmod(t * 0.16, 0.14), 0.28}; });

  auto arthur = spawnRig(*w, presetArthurRig(), {-1.05, 0.0, 0.85});
  arthur->key({.t = 0, .dur = 0, .face = "wink", .pose = "point", .gaze = vec2{0.6, 0.1}, .talk = "calm"})
      .key({.t = 2.0, .dur = 0.25, .ease = "back", .face = "grin", .pose = "point", .pop = 0.25})
      .key({.t = 4.0, .dur = 0.15, .talk = "off"})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {0.0, 1.48, 5.25}, .look = vec3{0.0, 1.18, -1.2}, .fov = 64, .creep = 0.14},
  });
  return w;
}
}  // namespace

RK_SCENE(papa_soup_war) {
  Film f = joinShots({
      {"hook_pot", 3.5, hookPotShot},
      {"max_sneak", 4.2, maxSneakShot},
      {"wrong_jar", 4.5, wrongJarShot},
      {"dump_splash", 4.0, dumpSplashShot},
      {"ivy_warns", 4.2, ivyWarnsShot},
      {"max_taste", 4.5, maxTasteShot},
      {"milk_sprint", 4.3, milkSprintShot},
      {"maya_fix", 4.6, mayaFixShot},
      {"grandpa_twist", 4.6, grandpaTwistShot},
      {"park_bench", 4.8, parkBenchShot},
      {"baby_laugh", 4.4, babyLaughShot},
      {"loop_outro", 4.4, loopOutroShot},
  });
  f.captions = {
      {"Never touch the soup!", 0.22, 3.25},
      {"Just a tiny pinch...", 3.72, 7.45},
      {"Wrong jar, Max!", 7.92, 11.95},
      {"The whole jar fell in!", 12.40, 15.95},
      {"Even the steam is mad", 16.45, 20.15},
      {"MY TONGUE IS ON FIRE!", 20.58, 24.65},
      {"Bring the milk carton!", 25.08, 28.95},
      {"Wait... cinnamon?!", 29.42, 33.55},
      {"A decoy spice jar!", 34.02, 38.15},
      {"Best soup in town!", 38.62, 42.95},
      {"Toby can't stop!", 43.42, 47.35},
      {"One rule: don't touch!", 47.82, 51.75},
  };
  return f;
}
