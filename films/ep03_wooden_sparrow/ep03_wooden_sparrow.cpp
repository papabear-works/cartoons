// Ep 3: The Wooden Sparrow — Series: "PapaBear's Town"
// Life Lesson: True strength isn't hiding your cracks — it's letting loved ones help carry the weight.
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

std::shared_ptr<World> porchDropShot() {
  auto w = std::make_shared<World>("golden");
  w->sun({0.45, 0.72, -0.75});
  breathe(*w, {.place = "mountains", .time = "golden", .strength = 0.4});
  w->add(subdivision({.fromX = -46.0, .toX = 46.0, .includeMountains = true, .includeGreenery = true}));
  w->nearShadow = {{2.9, 0.8, -5.8}, 16};
  w->farShadow = {{0, 0, -25.0}, 140, 250};

  // Wooden carved bird dropped on foreground sidewalk (below caption band)
  w->add(carvedSparrow({2.90, WALK_Y, -4.85}, 1.8, 0.4));

  auto arthur = spawnRig(*w, presetArthurRig(), {1.85, WALK_Y, -5.85});
  auto maya = spawnRig(*w, presetKidRig(), {3.95, WALK_Y, -5.85});

  arthur->key({.t = 0, .dur = 0, .face = "wince", .pose = "relaxed", .gaze = vec2{0.5, 0.4}, .sweat = 0.7})
      .key({.t = 0.8, .dur = 0.4, .pose = "slump", .face = "sad"})
      .live(*w);
  maya->key({.t = 0, .dur = 0, .face = "surprised", .pose = "shrug", .gaze = vec2{-0.6, 0.2}, .talk = "sad"})
      .key({.t = 0.3, .dur = 1.4, .ease = "linear", .at = vec3{3.45, WALK_Y, -5.75}, .walk = true, .stride = 0.7})
      .key({.t = 1.9, .dur = 0.3, .pose = "think", .face = "sad"})
      .key({.t = 3.8, .dur = 0.15, .talk = "off"})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {2.85, 1.48, -1.4}, .look = vec3{2.85, 1.2, -7.2}, .fov = 66, .creep = 0.12},
  });
  return w;
}

std::shared_ptr<World> proudRefusalShot() {
  auto w = std::make_shared<World>("golden");
  w->sun({0.45, 0.72, -0.75});
  w->add(subdivision({.fromX = -46.0, .toX = 46.0, .includeMountains = true, .includeGreenery = true}));
  w->nearShadow = {{2.9, 0.8, -5.8}, 16};
  w->farShadow = {{0, 0, -25.0}, 140, 250};

  auto arthur = spawnRig(*w, presetArthurRig(), {1.95, WALK_Y, -5.85});
  auto ivy = spawnRig(*w, presetIvyRig(), {4.00, WALK_Y, -5.85});

  arthur->key({.t = 0, .dur = 0, .face = "tired", .pose = "handOnHip", .gaze = vec2{0.6, 0.0}, .talk = "calm"})
      .key({.t = 1.4, .dur = 1.2, .ease = "linear", .at = vec3{1.65, WALK_Y, -5.85}, .walk = true, .stride = 0.65})
      .key({.t = 3.8, .dur = 0.15, .talk = "off"})
      .live(*w);
  ivy->key({.t = 0, .dur = 0, .face = "sad", .pose = "think", .gaze = vec2{-0.7, 0.0}})
      .key({.t = 0.2, .dur = 1.5, .ease = "linear", .at = vec3{3.35, WALK_Y, -5.85}, .walk = true, .stride = 0.7})
      .key({.t = 1.8, .dur = 0.3, .pose = "wave", .face = "sad"})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {2.9, 1.52, -1.35}, .look = vec3{2.9, 1.28, -7.4}, .fov = 66, .creep = 0.12},
  });
  return w;
}

std::shared_ptr<World> secretMendShot() {
  auto w = std::make_shared<World>("office");
  w->sun({0.35, 0.75, -0.8});
  w->add(indoorRoom(w.get(), {.style = RoomStyle::LivingRoom, .w = 7.4, .d = 6.4, .h = 3.3, .windowView = true}));
  w->nearShadow = {{0, 1.0, 0}, 12};
  w->farShadow.at = {0, 0, -4};

  // Mended wooden sparrow resting prominently on oak coffee table
  w->add(carvedSparrow({0.0, 0.42, 0.52}, 2.1, -0.35));

  auto maya = spawnRig(*w, presetKidRig(), {-1.30, 0.0, 0.85});
  auto max = spawnRig(*w, presetMaxRig(), {1.05, 0.0, 0.85});

  maya->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed", .gaze = vec2{0.5, 0.2}, .talk = "happy"})
      .key({.t = 0.2, .dur = 1.4, .ease = "linear", .at = vec3{-0.85, 0.0, 0.85}, .walk = true, .stride = 0.7})
      .key({.t = 1.8, .dur = 0.3, .pose = "point", .face = "laugh"})
      .key({.t = 3.8, .dur = 0.15, .talk = "off"})
      .live(*w);
  max->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .gaze = vec2{-0.6, 0.2}})
      .key({.t = 1.9, .dur = 0.3, .face = "grin", .handPoseL = HandPose::ThumbsUp, .pop = 0.25})
      .live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {0.0, 1.38, 5.35}, .look = vec3{0.0, 1.12, -1.4}, .fov = 66, .creep = 0.10},
  });
  return w;
}

std::shared_ptr<World> bedroomGiftShot() {
  auto w = std::make_shared<World>("roomNight");
  w->sun({0.3, 0.65, -0.8});
  w->add(indoorRoom(w.get(), {.style = RoomStyle::Bedroom, .w = 7.4, .d = 6.4, .h = 3.3, .accentCol = "#4f6d8a", .windowView = true}));
  w->lamps.push_back({{0.0, 1.85, 3.2}, hex("#ffdca8"), 1.15, 10.0});
  w->nearShadow = {{0, 1.0, 0}, 12};
  w->farShadow.at = {0, 0, -4};

  w->add(carvedSparrow({-1.45, 0.56, -1.95}, 1.8, 0.3));
  auto arthur = spawnRig(*w, presetArthurRig(), {-1.05, 0.0, 0.75});
  auto maya = spawnRig(*w, presetKidRig(), {0.15, 0.0, 0.90});
  auto toby = spawnRig(*w, presetBabyRig(), {1.05, 0.0, 1.00});

  arthur->key({.t = 0, .dur = 0, .face = "sad", .pose = "relaxed", .gaze = vec2{0.6, 0.1}, .talk = "sad"})
      .key({.t = 2.6, .dur = 0.3, .face = "happy", .pop = 0.25})
      .key({.t = 3.9, .dur = 0.15, .talk = "off"})
      .live(*w);
  maya->key({.t = 0, .dur = 0, .face = "happy", .pose = "wave", .gaze = vec2{-0.6, 0.0}}).live(*w);
  toby->key({.t = 0, .dur = 0, .face = "happy", .pose = "armsUp"}).live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {0.0, 1.38, 5.45}, .look = vec3{0.0, 1.15, -1.2}, .fov = 66, .creep = 0.12},
  });
  return w;
}
}  // namespace

RK_SCENE(ep03_wooden_sparrow) {
  Film f = joinShots({
      {"porch_drop", 4.5, porchDropShot},
      {"proud_refusal", 4.5, proudRefusalShot},
      {"secret_mend", 4.5, secretMendShot},
      {"bedroom_gift", 4.5, bedroomGiftShot},
  });
  f.captions = {
      {"His hands grew weak", 0.25, 4.10},
      {"Pride kept him silent", 4.75, 8.60},
      {"Mended in secret", 9.25, 13.10},
      {"Share the heavy weight", 13.75, 17.60},
  };
  return f;
}
