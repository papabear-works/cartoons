// The 3-Box Coffee Tower — 36-second fast-paced YouTube Short testing skit.
// Hook -> curiosity loop -> scientific observation (centre of mass) -> topple -> seamless loop outro.
// Every shot's own clock starts at 0. Lengths and speeds: box_tower_timing.txt
#include "kit.h"
using namespace rk;

namespace {
// ================================================================== layout (metres, y up)
// Square-side pavement on cityStreet(): free stretch x = -7 .. 2.5, z = -5.5 .. -9.7.
// Camera stays on the -z side looking toward +z (+x is picture LEFT, -x is picture RIGHT).
constexpr double TX = -2.0, TZ = -6.6;
constexpr double TABLE_W = 0.88, TABLE_D = 0.62, TABLE_H = 0.72;
constexpr double TOP_Y = WALK_Y + TABLE_H;  // 0.87 m

// Box sizes (w, h, d)
constexpr vec3 B1_SZ{0.44, 0.26, 0.34};  // blue base
constexpr vec3 B2_SZ{0.34, 0.24, 0.28};  // yellow mid
constexpr vec3 B3_SZ{0.26, 0.22, 0.24};  // red top
constexpr vec3 WEDGE_SZ{0.12, 0.04, 0.14};
constexpr double MUG_R = 0.055, MUG_H = 0.12;

constexpr double B1_Y = TOP_Y + B1_SZ.y / 2;            // 1.00
constexpr double B2_Y = TOP_Y + B1_SZ.y + B2_SZ.y / 2;  // 1.25
constexpr double B3_Y = TOP_Y + B1_SZ.y + B2_SZ.y + B3_SZ.y / 2;  // 1.48
constexpr double MUG_Y = TOP_Y + B1_SZ.y + B2_SZ.y + B3_SZ.y + MUG_H / 2;  // 1.65

// Standing positions (tighter to the table for natural grip & clean frame margins)
constexpr vec3 MAX_AT{TX - 0.66, WALK_Y, TZ};        // -2.66, picture RIGHT
constexpr vec3 IVY_AT{TX + 0.72, WALK_Y, TZ - 0.12}; // -1.28, picture LEFT

// Shared camera for seamless loop between hook (t=0) and loop outro (end)
constexpr vec3 HOOK_CAM_P{TX + 0.30, 1.44, TZ - 4.35};
constexpr vec3 HOOK_CAM_LOOK{TX + 0.02, 1.24, TZ};

// ================================================================== helpers
N makeBoxProp(vec3 sz, const std::string& col, Pat pat = Pat::Planks) {
  auto g = group();
  g->dynamic = true;
  auto m = surf(col, {.pattern = pat, .w = 0.32, .h = 0.16, .local = true});
  g->add(box(sz, {0, 0, 0}, m, {.r = 0.015}));
  // Painted dark corner/tape strip so tilt and spin read unmistakably
  auto stripe = surf("#f4efe2", {.local = true});
  g->add(box({sz.x + 0.004, 0.028, sz.z + 0.004}, {0, 0, 0}, stripe, {.r = 0.003}));
  return g;
}

N makeMug() {
  auto g = group();
  g->dynamic = true;
  auto ceramic = surf("#f5f0e6", {.local = true});
  auto coffee = surf("#3b2314", {.local = true});
  g->add(mesh(cylinderGeo(MUG_R, MUG_R * 0.92, MUG_H, 24), ceramic));
  g->add(mesh(cylinderGeo(MUG_R * 0.82, MUG_R * 0.82, 0.012, 20), coffee, {0, MUG_H / 2 - 0.004, 0}));
  // Handle on -x side
  auto h = mesh(torusGeo(0.036, 0.011, 10, 20, PI), ceramic, {-MUG_R * 0.9, 0, 0}, quat::axis({0, 0, 1}, PI / 2));
  g->add(h);
  return g;
}

N makeWedge() {
  auto g = group();
  g->dynamic = true;
  g->add(box(WEDGE_SZ, {0, 0, 0}, surf("#2fb36c", {.local = true}), {.r = 0.006}));
  return g;
}

N makeTable() {
  auto t = group();
  auto topMat = surf("#9c6d44", {.pattern = Pat::Planks, .w = 0.9, .h = 0.16});
  auto legMat = surf("#4a4e5c", {.pattern = Pat::Metal, .w = 0.4, .h = 0.4});
  // Tabletop
  t->add(box({TABLE_W, 0.055, TABLE_D}, {TX, TOP_Y - 0.0275, TZ}, topMat, {.r = 0.012}));
  // Four legs resting cleanly on WALK_Y
  double lx = TABLE_W / 2 - 0.055, lz = TABLE_D / 2 - 0.055, lh = TABLE_H - 0.055;
  for (int sx : {-1, 1})
    for (int sz : {-1, 1})
      t->add(box({0.055, lh, 0.055}, {TX + sx * lx, WALK_Y + lh / 2, TZ + sz * lz}, legMat, {.r = 0.008}));
  // Cross brace for visual depth & scale
  t->add(box({TABLE_W - 0.14, 0.04, 0.04}, {TX, WALK_Y + 0.18, TZ}, legMat, {.r = 0.005}));
  // Small crisp label plate on the front (-z) edge of the table
  auto plate = tex(256, 64, [](Canvas& c) {
    c.fillStyle("#f7f2e4");
    c.fillRect(0, 0, 256, 64);
    c.strokeStyle("#22242d");
    c.lineWidth(5);
    c.strokeRect(4, 4, 248, 56);
    c.fillStyle("#1d2230");
    c.font("BarlowCondensed-ExtraBold", 34);
    c.textAlign("center");
    c.textBaseline("middle");
    c.fillText("LAB BENCH 01", 128, 34);
  });
  t->add(decal(plate, 0.44, 0.11, {TX, TOP_Y - 0.03, TZ - TABLE_D / 2 - 0.002}, {.rot = {0, PI, 0}}));
  return bake(t);
}

struct Props { N b1, b2, b3, wedge, mug; };

Props addProps(World& w) {
  Props p{makeBoxProp(B1_SZ, "#2e6fd6"), makeBoxProp(B2_SZ, "#f0b82e"), makeBoxProp(B3_SZ, "#d94534"), makeWedge(), makeMug()};
  w.add(p.b1); w.add(p.b2); w.add(p.b3); w.add(p.wedge); w.add(p.mug);
  return p;
}

void putTower(const Props& p, double lean2 = 0, double lean3 = 0, bool showWedge = false, bool showMug = false) {
  p.b1->pos = {TX, B1_Y, TZ};
  p.b1->rot = {};
  p.b2->pos = {TX - 0.09, B2_Y, TZ};  // noticeably off-centre toward Max (picture right)
  p.b2->rot = quat::axis({0, 0, 1}, lean2);
  p.b3->pos = {TX - 0.17, B3_Y, TZ};  // even further off-centre!
  p.b3->rot = quat::axis({0, 0, 1}, lean3);
  p.wedge->visible = showWedge;
  if (showWedge) {
    p.wedge->pos = {TX + 0.03, TOP_Y + B1_SZ.y + WEDGE_SZ.y / 2, TZ};
    p.wedge->rot = {};
  }
  p.mug->visible = showMug;
  if (showMug) {
    p.mug->pos = {TX - 0.17 - std::sin(lean3) * (B3_SZ.y / 2 + MUG_H / 2), MUG_Y - (1 - std::cos(lean3)) * 0.04, TZ};
    p.mug->rot = quat::axis({0, 0, 1}, lean3);
  }
}

/** Shared street world for strict lighting, air, and set continuity across all 11 shots. */
std::shared_ptr<World> street() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.45, 0.85, -0.75});
  Look& L = w->look;
  L.sky = {"#5f7fce", "#86a0dd", "#c3d3ec"};
  L.clouds = 0.38;
  breathe(*w, {.place = "city", .time = "morning"});
  w->add(cityStreet());
  w->add(makeTable());
  w->add(parked({{-14, 0, 4.35, 0, "#1f4fa8", "sedan"}, {-6.5, 0, 4.35, 0, "#d8d4cc", "van"}, {5.0, 0, 4.35, 0, "#8a1a26", "estate"}, {13, 0, 4.35, 0, "#2c8a86", "sedan"}}));
  walker(*w, "gus", {-16, WALK_Y, 7.3}, {-4, WALK_Y, 7.3}, 1.0);
  walker(*w, "leo", {18, WALK_Y, 7.6}, {6, WALK_Y, 7.6}, 1.05);
  w->nearShadow = {{TX, 0.7, TZ}, 12};
  w->farShadow.at = {TX - 5, 0, 0};
  return w;
}

std::shared_ptr<Actor> addMax(World& w, double base = PI / 2) {
  auto a = w.keep(std::make_shared<Actor>("max", ActorOpt{.at = MAX_AT, .base = base, .turn = 0.65}));
  w.add(a->node);
  return a;
}
std::shared_ptr<Actor> addIvy(World& w, double base = -PI / 2) {
  auto a = w.keep(std::make_shared<Actor>("ivy", ActorOpt{.at = IVY_AT, .base = base, .turn = 0.65}));
  w.add(a->node);
  return a;
}

// Dust puff helper (simple fading spheres spawned parametrically from t)
N makeDustPuffs(World& w, int count) {
  auto g = group();
  auto m = uniqueMat("#e8e1d5", {.opacity = 0.55, .blend = Blend::Alpha, .depthWrite = false});
  for (int i = 0; i < count; i++) {
    auto s = mesh(icoGeo(0.08, 1), m);
    s->dynamic = true;
    s->visible = false;
    g->add(s);
  }
  w.add(g);
  return g;
}

void updateDust(N g, vec3 origin, double dt, double seed = 1) {
  if (dt <= 0 || dt > 1.2) {
    for (auto& k : g->kids) k->visible = false;
    return;
  }
  rng R(seed);
  double u = dt / 1.2;
  for (auto& k : g->kids) {
    double a = R() * 2 * PI;
    double sp = 0.25 + R() * 0.45;
    double up = 0.12 + R() * 0.28;
    k->visible = true;
    k->pos = origin + vec3{std::cos(a) * sp * dt, up * dt - 0.1 * dt * dt, std::sin(a) * sp * dt * 0.6};
    double sc = 0.5 + 1.8 * u * (1 - 0.5 * u);
    k->scl = {sc, sc * 0.75, sc};
  }
}

// ================================================================== shot 1: hook (2.8 s)
std::shared_ptr<World> hookShot() {
  auto w = street();
  auto p = addProps(*w);
  auto m = addMax(*w);
  auto iv = addIvy(*w);

  m->key({.t = 0, .dur = 0, .face = "smug", .pose = "relaxed", .gaze = vec2{0.05, 0.05}, .gripR = vec3{TX - B1_SZ.x / 2, B1_Y + 0.02, TZ - 0.06}, .talk = "shout"});
  m->key({.t = 0.9, .dur = 0.14, .ease = "back", .face = "grin", .lean = 3, .gripR = vec3{TX - 0.09 - B2_SZ.x / 2, B2_Y, TZ - 0.05}});
  m->key({.t = 2.0, .dur = 0.15, .face = "smug", .talk = "off"});
  m->blink({0.85, 2.15});
  m->live(*w);

  iv->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "hipsHands", .gaze = vec2{0.75, -0.2}});
  iv->key({.t = 1.1, .dur = 0.18, .browR = 14, .tilt = -4});
  iv->key({.t = 2.0, .dur = 0.16, .face = "deadpan", .tilt = 2});
  iv->blink({1.05, 2.3});
  iv->live(*w);

  w->tick([=](double t, World&) {
    double wob = 0.035 * std::sin(t * 9.0) * (1.0 - 0.25 * clamp(t / 2.8));
    putTower(p, wob * 0.6, wob * 1.4, false, false);
  });
  w->camera = cameraPath({
      {.t = 0, .p = HOOK_CAM_P, .look = HOOK_CAM_LOOK, .fov = 68, .creep = 0.14},
  });
  return w;
}

// ================================================================== shot 2: base (3.0 s)
std::shared_ptr<World> baseShot() {
  auto w = street();
  auto p = addProps(*w);
  auto m = addMax(*w);

  m->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .gaze = vec2{-0.35, 0.35}, .gripR = vec3{TX - 0.26, B1_Y + 0.08, TZ - 0.06}, .talk = "calm"});
  m->key({.t = 1.0, .dur = 0.45, .ease = "soft", .gripR = vec3{TX - B1_SZ.x / 2, B1_Y + 0.02, TZ - 0.06}, .lean = 4});
  m->key({.t = 1.8, .dur = 0.15, .face = "smug", .pose = "handOnHip", .gaze = vec2{0.1, 0.1}, .lean = 0, .talk = "off"});
  m->blink({1.75});
  m->live(*w);

  w->tick([=](double t, World&) {
    double k = ease(clamp((t - 0.2) / 1.15), "soft");
    p.b1->pos = mix(vec3{TX - 0.24, B1_Y + 0.14, TZ}, vec3{TX, B1_Y, TZ}, k);
    p.b1->rot = {};
    p.b2->visible = false;
    p.b3->visible = false;
    p.wedge->visible = false;
    p.mug->visible = false;
  });
  // Angled closer shot from -z/-x side (>30 deg shift from hook)
  w->camera = cameraPath({
      {.t = 0, .p = {TX - 1.55, 1.38, TZ - 2.75}, .look = vec3{TX - 0.38, 1.18, TZ}, .fov = 68, .creep = 0.08},
  });
  return w;
}

// ================================================================== shot 3: stack (3.2 s)
std::shared_ptr<World> stackShot() {
  auto w = street();
  auto p = addProps(*w);
  auto m = addMax(*w);

  m->key({.t = 0, .dur = 0, .face = "cheerful", .pose = "relaxed", .gaze = vec2{-0.3, 0.15}, .talk = "happy"});
  m->key({.t = 0.45, .dur = 0.3, .gripR = vec3{TX - 0.09 - B2_SZ.x / 2, B2_Y + 0.02, TZ - 0.05}});
  m->key({.t = 1.55, .dur = 0.3, .face = "grin", .gripR = vec3{TX - 0.17 - B3_SZ.x / 2, B3_Y + 0.02, TZ - 0.04}});
  m->key({.t = 2.6, .dur = 0.18, .face = "smug", .pose = "hipsHands", .talk = "off"});
  m->blink({1.48, 2.55});
  m->live(*w);

  w->tick([=](double t, World&) {
    p.b1->pos = {TX, B1_Y, TZ};
    double k2 = ease(clamp((t - 0.15) / 0.65), "soft");
    p.b2->visible = true;
    p.b2->pos = mix(vec3{TX - 0.25, B2_Y + 0.26, TZ}, vec3{TX - 0.09, B2_Y, TZ}, k2);
    double k3 = ease(clamp((t - 1.25) / 0.65), "soft");
    p.b3->visible = t >= 1.2;
    p.b3->pos = mix(vec3{TX - 0.28, B3_Y + 0.28, TZ}, vec3{TX - 0.17, B3_Y, TZ}, k3);
    p.b3->rot = quat::axis({0, 0, 1}, 0.025 * k3);
    p.wedge->visible = false;
    p.mug->visible = false;
  });
  w->camera = cameraPath({
      {.t = 0, .p = {TX + 0.65, 1.44, TZ - 3.05}, .look = vec3{TX - 0.34, 1.26, TZ}, .fov = 68, .creep = 0.1},
  });
  return w;
}

// ================================================================== shot 4: ivy_doubt (2.6 s)
std::shared_ptr<World> ivyDoubtShot() {
  auto w = street();
  auto p = addProps(*w);
  auto iv = addIvy(*w);
  putTower(p, 0.015, 0.04, false, false);

  iv->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "hipsHands", .gaze = vec2{0.6, -0.1}, .talk = "calm"});
  iv->key({.t = 0.35, .dur = 0.12, .brows = "skeptic", .browR = 16, .tilt = -4, .gaze = vec2{0.85, -0.25}});
  iv->key({.t = 1.6, .dur = 0.18, .face = "smug", .brows = "flat", .browR = 0, .tilt = 2, .talk = "off"});
  iv->blink({0.32, 1.55});
  iv->live(*w);

  // Close shot on Ivy, staying on the -z side (respects 180-degree line)
  w->camera = cameraPath({
      {.t = 0, .p = {IVY_AT.x - 0.45, 1.44, IVY_AT.z - 2.15}, .look = vec3{IVY_AT.x, 1.34, IVY_AT.z}, .fov = 68, .creep = 0.1},
  });
  return w;
}

// ================================================================== shot 5: lean (3.4 s)
std::shared_ptr<World> leanShot() {
  auto w = street();
  auto p = addProps(*w);
  auto m = addMax(*w);
  auto iv = addIvy(*w);

  m->key({.t = 0, .dur = 0, .face = "smug", .pose = "relaxed", .gaze = vec2{-0.3, 0.05}, .talk = "happy"});
  m->key({.t = 0.85, .dur = 0.18, .gripR = vec3{TX - 0.17 - B3_SZ.x / 2, B3_Y, TZ - 0.03}});
  m->key({.t = 1.25, .dur = 0.2, .pose = "shrug", .face = "cheerful", .gaze = vec2{-0.7, 0.0}});
  m->key({.t = 2.6, .dur = 0.15, .face = "smug", .talk = "off"});
  m->blink({1.2, 2.55});
  m->live(*w);

  iv->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "hipsHands", .gaze = vec2{0.75, -0.15}});
  iv->key({.t = 1.15, .dur = 0.08, .face = "spot", .gaze = vec2{0.85, -0.35}});  // sees the wobble 3 frames after the tap!
  iv->key({.t = 1.28, .dur = 0.15, .face = "wince", .lean = -3});
  iv->blink({1.25, 2.4});
  iv->live(*w);

  w->tick([=](double t, World&) {
    double dt = t - 1.05;
    double wob = dt > 0 ? 0.075 * std::sin(dt * 11.0) * std::exp(-1.2 * dt) : 0.0;
    putTower(p, wob * 0.45, 0.03 + wob, false, false);
  });
  w->camera = cameraPath({
      {.t = 0, .p = {TX + 0.22, 1.44, TZ - 4.25}, .look = vec3{TX + 0.02, 1.24, TZ}, .fov = 68, .creep = 0.10},
  });
  return w;
}

// ================================================================== shot 6: shim (3.2 s)
std::shared_ptr<World> shimShot() {
  auto w = street();
  auto p = addProps(*w);
  auto m = addMax(*w);

  m->key({.t = 0, .dur = 0, .face = "stern", .pose = "relaxed", .gaze = vec2{-0.35, 0.25}, .lean = 4, .talk = "calm"});
  m->key({.t = 0.65, .dur = 0.35, .gripR = vec3{TX - 0.02, TOP_Y + B1_SZ.y + 0.02, TZ - 0.06}});
  m->key({.t = 1.8, .dur = 0.2, .gripR = vec3{TX + 0.02, TOP_Y + B1_SZ.y + 0.02, TZ - 0.06}});
  m->key({.t = 2.4, .dur = 0.2, .face = "smug", .pose = "handOnHip", .lean = 0, .talk = "off"});
  m->blink({2.32});
  m->live(*w);

  w->tick([=](double t, World&) {
    putTower(p, 0.012, 0.028, false, false);
    double k = ease(clamp((t - 0.45) / 1.35), "soft");
    p.wedge->visible = true;
    p.wedge->pos = mix(vec3{TX - 0.30, TOP_Y + B1_SZ.y + WEDGE_SZ.y / 2 + 0.06, TZ - 0.08},
                       vec3{TX + 0.03, TOP_Y + B1_SZ.y + WEDGE_SZ.y / 2, TZ}, k);
    p.wedge->rot = {};
  });
  w->camera = cameraPath({
      {.t = 0, .p = {TX + 0.95, 1.38, TZ - 2.85}, .look = vec3{TX - 0.30, 1.20, TZ}, .fov = 68, .creep = 0.08},
  });
  return w;
}

// ================================================================== shot 7: mug (3.4 s)
std::shared_ptr<World> mugShot() {
  auto w = street();
  auto p = addProps(*w);
  auto m = addMax(*w);

  m->key({.t = 0, .dur = 0, .face = "grin", .pose = "relaxed", .gaze = vec2{-0.3, -0.1}, .talk = "happy"});
  m->key({.t = 0.35, .dur = 0.3, .gripR = vec3{TX - 0.25, MUG_Y + 0.16, TZ - 0.04}});
  m->key({.t = 1.4, .dur = 0.45, .ease = "soft", .gripR = vec3{TX - 0.17 - MUG_R, MUG_Y, TZ - 0.02}, .face = "smug"});
  m->key({.t = 2.35, .dur = 0.2, .pose = "hipsHands", .gaze = vec2{0.05, 0.0}, .talk = "off"});
  m->blink({2.28});
  m->live(*w);

  w->tick([=](double t, World&) {
    putTower(p, 0.015, 0.035, true, false);
    double k = ease(clamp((t - 0.25) / 1.55), "soft");
    p.mug->visible = true;
    vec3 pStart{TX - 0.30, MUG_Y + 0.22, TZ - 0.02};
    vec3 pEnd{TX - 0.17, MUG_Y, TZ};
    p.mug->pos = mix(pStart, pEnd, k);
    p.mug->rot = quat::axis({0, 0, 1}, 0.035 * k);
  });
  w->camera = cameraPath({
      {.t = 0, .p = {TX - 1.15, 1.50, TZ - 2.85}, .look = vec3{TX - 0.36, 1.32, TZ}, .fov = 68, .creep = 0.10},
  });
  return w;
}

// ================================================================== shot 8: creak (3.0 s)
std::shared_ptr<World> creakShot() {
  auto w = street();
  auto p = addProps(*w);
  auto m = addMax(*w);

  // Textbook reaction timing: cause -> eyes (0.08 s) -> head (0.16 s) -> blink -> face flip -> arms
  m->key({.t = 0, .dur = 0, .face = "smug", .pose = "hipsHands", .gaze = vec2{0.0, 0.0}});
  m->key({.t = 0.50, .dur = 0.08, .face = "spot", .gaze = vec2{-0.85, -0.35}});           // eyes find the creak
  m->key({.t = 0.62, .dur = 0.16, .ease = "back", .yaw = -0.55, .tilt = -4});             // head follows
  m->key({.t = 1.15, .dur = 0.06, .face = "nervous", .pop = 1, .sweat = 1, .talk = "worried"}); // face flips behind blink
  m->key({.t = 1.24, .dur = 0.18, .ease = "back", .pose = "armsUp", .lean = -4, .shake = 0.8});
  m->key({.t = 2.55, .dur = 0.12, .talk = "off"});
  m->blink({1.12, 2.2});
  m->live(*w);

  w->tick([=](double t, World&) {
    double lean = 0.035 + (t > 0.4 ? 0.11 * ease(clamp((t - 0.4) / 2.2), "in") : 0);
    putTower(p, lean * 0.45, lean, true, true);
  });
  w->camera = cameraPath({
      {.t = 0, .p = {MAX_AT.x + 0.45, 1.50, MAX_AT.z - 2.25}, .look = vec3{MAX_AT.x + 0.02, 1.42, MAX_AT.z}, .fov = 68, .creep = 0.10},
  });
  return w;
}

// ================================================================== shot 9: topple (3.4 s)
std::shared_ptr<World> toppleShot() {
  auto w = street();
  auto p = addProps(*w);
  auto m = addMax(*w);
  auto iv = addIvy(*w);
  auto dust = makeDustPuffs(*w, 10);

  m->key({.t = 0, .dur = 0, .face = "nervous", .pose = "armsUp", .gaze = vec2{-0.6, -0.2}, .sweat = 1, .talk = "shout"});
  m->key({.t = 0.55, .dur = 0.06, .face = "panic", .pop = 1, .lean = -6});
  m->key({.t = 1.35, .dur = 0.25, .face = "wince", .pose = "duck", .lean = 4});
  m->key({.t = 2.4, .dur = 0.2, .face = "dazed", .pose = "slump", .talk = "off"});
  m->blink({0.52, 1.32});
  m->live(*w);

  iv->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "hipsHands", .gaze = vec2{0.8, -0.2}});
  iv->key({.t = 0.72, .dur = 0.08, .face = "surprised", .pop = 0.5});  // delayed slightly behind Max (farther away)
  iv->key({.t = 1.7, .dur = 0.2, .face = "smug", .pose = "handOnHip"});
  iv->blink({0.7, 1.66});
  iv->live(*w);

  w->tick([=](double t, World&) {
    p.b1->pos = {TX, B1_Y, TZ};
    p.b1->rot = {};

    // Box 3 tips around its -x edge, then free-falls under g = 9.8 m/s^2
    double tTip = 0.25, tFall = 0.92;
    if (t < tTip) {
      putTower(p, 0.06, 0.14, true, true);
      updateDust(dust, {0, -10, 0}, -1);
      return;
    }

    double u = clamp((t - tTip) / (tFall - tTip));
    double a3 = 0.14 + 1.05 * u * u;
    double a2 = 0.06 + 0.55 * u * u;
    if (t < tFall) {
      putTower(p, a2, a3, true, true);
      updateDust(dust, {0, -10, 0}, -1);
      return;
    }

    // Free fall after tFall (pure gravity: -4.9 * dt * dt)
    double dt = t - tFall;
    // Box 3 -> pavement on picture RIGHT (x = TX - 0.62)
    double y3 = B3_Y - 0.08 - 4.9 * dt * dt;
    double land3 = WALK_Y + B3_SZ.y / 2;
    if (y3 <= land3) {
      double db = dt - std::sqrt((B3_Y - 0.08 - land3) / 4.9);
      double bounce = db > 0 && db < 0.28 ? 0.09 * std::sin(db / 0.28 * PI) : 0;
      p.b3->pos = {TX - 0.56 - 0.12 * std::min(db, 0.35), land3 + bounce, TZ - 0.10};
      p.b3->rot = quat::axis({0, 0, 1}, PI / 2 + 0.06);
      updateDust(dust, {TX - 0.52, WALK_Y + 0.04, TZ - 0.08}, db, 7);
    } else {
      p.b3->pos = {TX - 0.22 - 0.55 * dt, y3, TZ - 0.18 * dt};
      p.b3->rot = quat::axis({0, 0, 1}, 1.19 + 3.2 * dt);
      updateDust(dust, {0, -10, 0}, -1);
    }

    // Box 2 tumbles onto tabletop left edge / pavement
    double y2 = B2_Y - 4.9 * dt * dt;
    double land2 = TOP_Y + B2_SZ.y / 2;
    if (y2 <= land2) {
      p.b2->pos = {TX + 0.16, land2, TZ + 0.04};
      p.b2->rot = quat::axis({0, 0, 1}, -0.04);
    } else {
      p.b2->pos = {TX - 0.09 + 0.35 * dt, y2, TZ + 0.04};
      p.b2->rot = quat::axis({0, 0, 1}, 0.61 - 2.0 * dt);
    }

    // Wedge slides slightly on box 1
    p.wedge->visible = true;
    p.wedge->pos = {TX + 0.08 + 0.18 * std::min(dt, 0.5), TOP_Y + B1_SZ.y + WEDGE_SZ.y / 2, TZ - 0.05};
    p.wedge->rot = quat::axis({0, 1, 0}, 0.35 * std::min(dt, 0.6));

    // Mug arcs cleanly onto pavement front-right
    double ym = MUG_Y - 0.1 - 4.9 * dt * dt;
    double landM = WALK_Y + MUG_H / 2;
    p.mug->visible = true;
    if (ym <= landM) {
      p.mug->pos = {TX - 0.32, landM, TZ - 0.52};
      p.mug->rot = quat::axis({0, 0, 1}, PI / 2);
    } else {
      p.mug->pos = {TX - 0.24 - 0.16 * dt, ym, TZ - 0.95 * dt};
      p.mug->rot = quat::axis({1, 0, 0}, -2.8 * dt);
    }
  });
  // Slight impact shake when box 3 hits the pavement
  w->camera = [=](double t, Camera& c) {
    c.pos = {TX + 0.28, 1.46, TZ - 4.45};
    double hit = t - 1.42;
    if (hit > 0 && hit < 0.6) {
      c.pos.y += 0.025 * std::sin(47 * hit) * std::exp(-7 * hit);
      c.pos.x += 0.015 * std::cos(41 * hit) * std::exp(-8 * hit);
    }
    c.lookAt({TX + 0.02, 1.20, TZ});
    c.fov = 68;
  };
  return w;
}

// ================================================================== shot 10: aftermath (3.8 s)
std::shared_ptr<World> aftermathShot() {
  auto w = street();
  auto p = addProps(*w);
  auto m = addMax(*w);
  auto iv = addIvy(*w);

  // Scattered resting state matches end of toppleShot
  p.b1->pos = {TX, B1_Y, TZ};
  p.b2->pos = {TX + 0.16, TOP_Y + B2_SZ.y / 2, TZ + 0.04};
  p.b2->rot = quat::axis({0, 0, 1}, -0.04);
  p.b3->pos = {TX - 0.60, WALK_Y + B3_SZ.y / 2, TZ - 0.10};
  p.b3->rot = quat::axis({0, 0, 1}, PI / 2 + 0.06);
  p.wedge->pos = {TX + 0.17, TOP_Y + B1_SZ.y + WEDGE_SZ.y / 2, TZ - 0.05};
  p.wedge->rot = quat::axis({0, 1, 0}, 0.21);
  p.mug->pos = {TX - 0.32, WALK_Y + MUG_H / 2, TZ - 0.52};
  p.mug->rot = quat::axis({0, 0, 1}, PI / 2);

  m->key({.t = 0, .dur = 0, .face = "dazed", .pose = "slump", .gaze = vec2{0.0, 0.35}, .sweat = 1});
  m->key({.t = 0.85, .dur = 0.15, .face = "wince", .gaze = vec2{0.6, 0.1}});
  m->key({.t = 2.0, .dur = 0.2, .face = "nervous", .sweat = 1});
  m->blink({0.82, 1.95});
  m->live(*w);

  iv->key({.t = 0, .dur = 0, .face = "smug", .pose = "shrug", .gaze = vec2{0.65, 0.05}, .talk = "calm"});
  iv->key({.t = 2.4, .dur = 0.18, .face = "wink", .pose = "handOnHip", .talk = "off"});
  iv->blink({1.2, 2.35});
  iv->live(*w);

  w->camera = cameraPath({
      {.t = 0, .p = {TX + 0.18, 1.44, TZ - 4.25}, .look = vec3{TX + 0.02, 1.24, TZ}, .fov = 68, .creep = 0.08},
  });
  return w;
}

// ================================================================== shot 11: loop (4.2 s)
// Returns to the EXACT hook camera framing & confident smirk so YouTube Shorts loops seamlessly!
std::shared_ptr<World> loopShot() {
  auto w = street();
  auto p = addProps(*w);
  auto m = addMax(*w);
  auto iv = addIvy(*w);

  m->key({.t = 0, .dur = 0, .face = "nervous", .pose = "slump", .gaze = vec2{-0.3, 0.35}});
  m->key({.t = 0.95, .dur = 0.12, .face = "spot", .gaze = vec2{-0.2, 0.1}});
  m->key({.t = 1.55, .dur = 0.14, .ease = "back", .face = "grin", .pose = "relaxed", .gripR = vec3{TX - B1_SZ.x / 2, B1_Y + 0.02, TZ - 0.06}, .talk = "shout"});
  m->key({.t = 3.25, .dur = 0.15, .face = "smug", .gaze = vec2{0.05, 0.05}, .talk = "off"});
  m->blink({0.92, 1.52, 3.18});
  m->live(*w);

  iv->key({.t = 0, .dur = 0, .face = "content", .pose = "hipsHands", .gaze = vec2{0.75, -0.15}});
  iv->key({.t = 1.7, .dur = 0.18, .face = "suspicious", .browR = 14});
  iv->blink({1.65, 3.1});
  iv->live(*w);

  w->tick([=](double t, World&) {
    double k = ease(clamp((t - 0.7) / 1.15), "soft");
    double wob = t > 2.2 ? 0.025 * std::sin((t - 2.2) * 8.0) : 0.0;
    p.b1->pos = {TX, B1_Y, TZ};
    p.b1->rot = {};
    p.b2->visible = t > 1.3;
    p.b2->pos = mix(vec3{TX + 0.16, TOP_Y + B2_SZ.y / 2, TZ + 0.04}, vec3{TX - 0.09, B2_Y, TZ}, k);
    p.b2->rot = quat::axis({0, 0, 1}, wob * 0.6);
    p.b3->visible = t > 1.8;
    double k3 = ease(clamp((t - 1.8) / 0.7), "soft");
    p.b3->pos = mix(vec3{TX - 0.17, B3_Y + 0.25, TZ}, vec3{TX - 0.17, B3_Y, TZ}, k3);
    p.b3->rot = quat::axis({0, 0, 1}, wob * 1.4);
    p.wedge->visible = false;
    p.mug->visible = false;
  });
  w->camera = cameraPath({
      {.t = 0, .p = HOOK_CAM_P, .look = HOOK_CAM_LOOK, .fov = 68, .creep = 0.0},
  });
  return w;
}
}  // namespace

RK_SCENE(box_tower) {
  Film f = joinShots({
      {"hook", 2.8, hookShot},
      {"base", 3.0, baseShot},
      {"stack", 3.2, stackShot},
      {"ivy_doubt", 2.6, ivyDoubtShot},
      {"lean", 3.4, leanShot},
      {"shim", 3.2, shimShot},
      {"mug", 3.4, mugShot},
      {"creak", 3.0, creakShot},
      {"topple", 3.4, toppleShot},
      {"aftermath", 3.8, aftermathShot},
      {"loop", 4.2, loopShot},
  });
  // Captions aligned to the spoken thoughts (sits at 70% height; 62-78% band kept clear)
  f.captions = {
      {"This tower", 0.20, 0.75}, {"breaks", 0.75, 1.15}, {"physics!", 1.15, 1.85},
      {"Step one:", 3.00, 3.65}, {"a solid", 3.65, 4.15}, {"base.", 4.15, 4.75},
      {"Step two:", 6.00, 6.65}, {"stack it", 6.65, 7.15}, {"fast!", 7.15, 7.80},
      {"Your center", 9.20, 9.80}, {"of mass is", 9.80, 10.40}, {"screaming.", 10.40, 11.15},
      {"Relax!", 11.80, 12.35}, {"Friction", 12.35, 12.90}, {"handles", 12.90, 13.45}, {"everything.", 13.45, 14.15},
      {"One tiny", 15.20, 15.80}, {"science", 15.80, 16.35}, {"wedge.", 16.35, 17.05},
      {"And now,", 18.40, 19.00}, {"the ultimate", 19.00, 19.75}, {"test.", 19.75, 20.50},
      {"Wait...", 21.80, 22.35}, {"why is it", 22.35, 22.95}, {"leaning?", 22.95, 23.80},
      {"No, no,", 24.80, 25.45}, {"NO!", 25.45, 26.85},
      {"Gravity", 28.20, 28.80}, {"wins.", 28.80, 29.35}, {"Every", 29.35, 29.85}, {"time.", 29.85, 30.65},
      {"Forget that.", 32.00, 32.85}, {"Watch", 32.85, 33.40}, {"THIS!", 33.40, 34.40},
  };
  return f;
}
