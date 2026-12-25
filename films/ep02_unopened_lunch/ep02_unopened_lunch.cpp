// Ep 2: The Torn Lunchbox — Series: "PapaBear's Town"
// Life Lesson: Before judging someone's tired hands, look at what they quietly gave up for you.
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

std::shared_ptr<World> rushBagShot() {
  auto w = std::make_shared<World>("dawn");
  w->sun({0.4, 0.55, -0.75});
  breathe(*w, {.place = "mountains", .time = "dawn", .strength = 0.5});
  w->add(subdivision({.fromX = -46.0, .toX = 46.0, .includeMountains = true, .includeGreenery = true}));
  w->nearShadow = {{-15.0, 0.8, -5.8}, 16};
  w->farShadow = {{0, 0, -25.0}, 140, 250};

  w->add(paperLunchBag({-15.0, WALK_Y, -5.5}, 0.2));
  auto claire = spawnRig(*w, presetClaireRig(), {-16.15, WALK_Y, -5.8});
  auto maya = spawnRig(*w, presetKidRig(), {-14.05, WALK_Y, -5.8});

  claire->key({.t = 0, .dur = 0, .face = "tired", .pose = "handOnHip", .gaze = vec2{0.6, 0.2}, .talk = "calm"})
      .key({.t = 0.2, .dur = 1.5, .ease = "linear", .at = vec3{-15.70, WALK_Y, -5.8}, .walk = true, .stride = 0.7})
      .key({.t = 3.8, .dur = 0.15, .talk = "off"})
      .live(*w);
  maya->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "relaxed", .gaze = vec2{-0.6, -0.1}})
      .key({.t = 1.6, .dur = 0.3, .face = "sad", .pose = "slump"})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {-15.05, 1.48, -1.35}, .look = vec3{-15.05, 1.25, -7.2}, .fov = 66, .creep = 0.12},
  });
  return w;
}

std::shared_ptr<World> mayaSnapShot() {
  auto w = std::make_shared<World>("office");
  w->sun({0.35, 0.75, -0.8});
  w->add(indoorRoom(w.get(), {.style = RoomStyle::LivingRoom, .w = 7.4, .d = 6.4, .h = 3.3, .windowView = true}));
  w->nearShadow = {{0, 1.0, 0}, 12};
  w->farShadow.at = {0, 0, -4};

  w->add(paperLunchBag({0.0, 0.42, 0.50}, -0.15));
  auto maya = spawnRig(*w, presetKidRig(), {-1.05, 0.0, 0.85});
  auto claire = spawnRig(*w, presetClaireRig(), {1.05, 0.0, 0.85});

  maya->key({.t = 0, .dur = 0, .face = "angry", .pose = "point", .gaze = vec2{0.7, -0.1}, .talk = "angry"})
      .key({.t = 3.8, .dur = 0.15, .talk = "off"})
      .live(*w);
  claire->key({.t = 0, .dur = 0, .face = "sad", .pose = "slump", .gaze = vec2{-0.5, 0.1}})
      .key({.t = 2.4, .dur = 1.9, .ease = "linear", .at = vec3{1.95, 0.0, 0.85}, .walk = true, .stride = 0.85})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {0.0, 1.38, 5.45}, .look = vec3{0.0, 1.15, -1.4}, .fov = 66, .creep = 0.10},
  });
  return w;
}

std::shared_ptr<World> nightNoteShot() {
  auto w = std::make_shared<World>("roomNight");
  w->sun({0.3, 0.65, -0.8});
  w->add(indoorRoom(w.get(), {.style = RoomStyle::LivingRoom, .w = 7.4, .d = 6.4, .h = 3.3, .windowView = true}));
  w->lamps.push_back({{0.0, 1.85, 3.2}, hex("#ffdca8"), 1.15, 10.0});
  w->nearShadow = {{0, 1.0, 0}, 12};
  w->farShadow.at = {0, 0, -4};

  // Coffee table holds open bag & Claire's tucked note + meal voucher
  w->add(paperLunchBag({-0.30, 0.42, 0.52}, 0.2));
  w->add(noteCard({0.20, 0.425, 0.54}, -0.18));

  auto evelyn = spawnRig(*w, presetEvelynRig(), {-1.05, 0.0, 0.90});
  auto maya = spawnRig(*w, presetKidRig(), {1.05, 0.0, 0.90});

  evelyn->key({.t = 0, .dur = 0, .face = "sad", .pose = "handOnHip", .gaze = vec2{0.6, 0.1}, .talk = "sad"})
      .key({.t = 3.8, .dur = 0.15, .talk = "off"})
      .live(*w);
  maya->key({.t = 0, .dur = 0, .face = "surprised", .pose = "think"})
      .key({.t = 1.9, .dur = 0.35, .face = "sad", .pose = "slump", .gaze = vec2{-0.5, 0.2}})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {0.0, 1.35, 5.35}, .look = vec3{0.0, 1.08, -1.3}, .fov = 66, .creep = 0.12},
  });
  return w;
}

std::shared_ptr<World> frontWindowShot() {
  auto w = std::make_shared<World>("roomNight");
  w->sun({0.3, 0.65, -0.8});
  w->add(indoorRoom(w.get(), {.style = RoomStyle::KidsNursery, .w = 7.2, .d = 6.0, .h = 3.2, .wallCol = "#ebe2d2", .accentCol = "#527aa4", .windowView = true}));
  w->lamps.push_back({{0.0, 1.85, 3.2}, hex("#ffdca8"), 1.15, 10.0});
  w->nearShadow = {{0, 1.0, 0}, 12};
  w->farShadow.at = {0, 0, -4};

  auto maya = spawnRig(*w, presetKidRig(), {0.75, 0.0, 0.70});
  maya->key({.t = 0, .dur = 0, .face = "sad", .pose = "think", .yaw = -0.25, .talk = "sad"})
      .key({.t = 0.2, .dur = 1.6, .ease = "linear", .at = vec3{0.45, 0.0, 0.75}, .walk = true, .stride = 0.65})
      .key({.t = 2.0, .dur = 0.3, .pose = "slump", .face = "sad", .yaw = 0.0})
      .key({.t = 3.8, .dur = 0.15, .talk = "off"})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {0.0, 1.28, 5.25}, .look = vec3{0.0, 1.08, -1.6}, .fov = 66, .creep = 0.14},
  });
  return w;
}
}  // namespace

RK_SCENE(ep02_unopened_lunch) {
  Film f = joinShots({
      {"rush_bag", 4.5, rushBagShot},
      {"maya_snap", 4.5, mayaSnapShot},
      {"night_note", 4.5, nightNoteShot},
      {"front_window", 4.5, frontWindowShot},
  });
  f.captions = {
      {"Another rushed morning", 0.25, 4.10},
      {"Never any time for me!", 4.75, 8.60},
      {"She gave me her dinner", 9.25, 13.10},
      {"See what love gives up", 13.75, 17.60},
  };
  return f;
}
