// town_tour.cpp — Showcase of studio::env mountain town, suburban houses, greenery, and indoor room prefabs.
#include "../../environments/town_env.h"
#include "../../rigs/custom_rig.h"
using namespace rk;
using namespace studio::env;
using namespace studio::rig;

namespace {
std::shared_ptr<World> mountainTownWorld() {
  auto w = std::make_shared<World>("country");
  w->look.clouds = 0.45;
  w->sun({0.45, 0.85, -0.65});
  breathe(*w, {.place = "mountains", .time = "morning", .strength = 0.45});
  w->add(subdivision({.fromX = -46.0, .toX = 46.0, .includeMountains = true, .includeGreenery = true}));
  w->nearShadow = {{0, 1.0, -4.0}, 28};
  w->farShadow = {{0, 0, -25.0}, 150, 260};
  return w;
}

std::shared_ptr<ModularActor> spawnRig(World& w, RigSpec spec, vec3 at) {
  auto a = w.keep(std::make_shared<ModularActor>(std::move(spec), RigOpt{.at = at, .base = PI}));
  w.add(a->node);
  return a;
}

// ------------------------------------------------------------------ shot 0: sweeping mountain valley & town view
std::shared_ptr<World> mountainTownShot() {
  auto w = mountainTownWorld();

  auto ivy = spawnRig(*w, presetIvyRig(), {4.2, WALK_Y, -5.8});
  ivy->key({.t = 0, .dur = 0, .face = "happy", .pose = "wave"}).live(*w);

  auto max = spawnRig(*w, presetMaxRig(), {-0.2, WALK_Y, -5.4});
  max->key({.t = 0, .dur = 0, .face = "grin", .pose = "relaxed"})
      .key({.t = 0.1, .dur = 3.1, .ease = "linear", .at = vec3{2.4, WALK_Y, -5.4}, .walk = true, .stride = 1.0})
      .live(*w);

  // Open Mountain View Park vista reveals snow-capped peaks & houses behind characters
  w->camera = cameraPath({
      {.t = 0, .p = {2.4, 2.15, 6.2}, .look = vec3{2.8, 4.8, -32.0}, .fov = 72, .creep = 0.25},
  });
  return w;
}

// ------------------------------------------------------------------ shot 1: suburban lawns, houses, fences & greenery close-up
std::shared_ptr<World> suburbCloseShot() {
  auto w = mountainTownWorld();

  auto kid = spawnRig(*w, presetKidRig(), {-15.8, WALK_Y, -6.0});
  kid->key({.t = 0, .dur = 0, .face = "laugh", .pose = "armsUp"})
      .key({.t = 1.6, .dur = 0.25, .ease = "back", .pose = "wave", .face = "happy"})
      .live(*w);

  auto max = spawnRig(*w, presetMaxRig(), {-14.2, WALK_Y, -6.0});
  max->key({.t = 0, .dur = 0, .face = "cheerful", .pose = "handOnHip", .talk = "happy"})
      .key({.t = 2.6, .dur = 0.1, .talk = "off", .face = "grin"})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {-15.0, 1.85, 6.2}, .look = vec3{-15.0, 2.1, -13.0}, .fov = 66, .creep = 0.18},
  });
  return w;
}

// ------------------------------------------------------------------ shot 2: cozy indoor LivingRoom + outdoor mountain window view
std::shared_ptr<World> livingRoomShot() {
  auto w = std::make_shared<World>("office");
  w->look.clouds = 0.35;
  w->sun({0.35, 0.75, -0.8});
  w->add(indoorRoom(w.get(), {.style = RoomStyle::LivingRoom, .w = 7.6, .d = 6.4, .h = 3.3, .windowView = true}));
  w->nearShadow = {{0, 1.0, 0}, 12};
  w->farShadow.at = {0, 0, -4};

  auto max = spawnRig(*w, presetMaxRig(), {-1.05, 0.0, 0.75});
  auto ivy = spawnRig(*w, presetIvyRig(), {1.05, 0.0, 0.75});
  max->key({.t = 0, .dur = 0, .face = "cheerful", .pose = "shrug", .talk = "happy"})
      .key({.t = 2.6, .dur = 0.12, .talk = "off", .face = "grin"})
      .live(*w);
  ivy->key({.t = 0, .dur = 0, .face = "happy", .pose = "handOnHip"}).live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {0.0, 1.45, 5.55}, .look = vec3{0.0, 1.25, -1.6}, .fov = 68, .creep = 0.10},
  });
  return w;
}

// ------------------------------------------------------------------ shot 3: cozy indoor KidsNursery / playroom prefab
std::shared_ptr<World> kidsNurseryShot() {
  auto w = std::make_shared<World>("office");
  w->sun({0.35, 0.75, -0.8});
  w->add(indoorRoom(w.get(), {
      .style = RoomStyle::KidsNursery,
      .w = 7.2,
      .d = 6.0,
      .h = 3.2,
      .wallCol = "#f3e9d8",
      .accentCol = "#78a4c8",
      .windowView = true,
  }));
  w->nearShadow = {{0, 1.0, 0}, 12};
  w->farShadow.at = {0, 0, -4};

  auto kid = spawnRig(*w, presetKidRig(), {0.95, 0.0, 0.95});
  auto baby = spawnRig(*w, presetBabyRig(), {-0.95, 0.0, 1.05});
  kid->key({.t = 0, .dur = 0, .face = "happy", .pose = "wave"}).live(*w);
  baby->key({.t = 0, .dur = 0, .face = "happy", .pose = "armsUp", .pop = 0.45}).live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {0.0, 1.35, 5.35}, .look = vec3{0.0, 1.08, -1.5}, .fov = 66, .creep = 0.10},
  });
  return w;
}
}  // namespace

RK_SCENE(town_tour) {
  Film f = joinShots({
      {"mountain_town", 3.5, mountainTownShot},
      {"suburb_close", 3.5, suburbCloseShot},
      {"living_room", 3.5, livingRoomShot},
      {"kids_nursery", 3.5, kidsNurseryShot},
  });
  f.captions = {
      {"Scenic valley", 0.20, 1.65}, {"& mountain town", 1.65, 3.20},
      {"6 house styles", 3.70, 5.20}, {"& lush greenery", 5.20, 6.75},
      {"Cozy indoor", 7.20, 8.70}, {"living rooms", 8.70, 10.25},
      {"& kids bedrooms", 10.70, 12.20}, {"ready to film!", 12.20, 13.70},
  };
  return f;
}
