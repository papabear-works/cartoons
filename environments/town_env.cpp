// Modular 2.5D outdoor town/subdivision & indoor room prefabs (outside engine/).
#include "town_env.h"
#include <algorithm>
#include <cmath>

namespace studio::env {
using namespace rk;

namespace {
const std::string INK = "#1b1d28";

Mat flatM(const std::string& col, double rough = 0.92, double emit = 0.0) {
  return surf(col, {.pattern = Pat::None, .rough = rough, .emit = emit});
}

// Calibrate albedo for bright outdoor sun presets while keeping rich hue saturation
std::string sunCal(const std::string& col, double k = 0.72, double sat = 0.92) {
  color c = hex(col);
  double y = 0.2126 * c.r + 0.7152 * c.g + 0.0722 * c.b;
  return toHex(mix(color{y, y, y}, c, sat) * k);
}

// Deterministic ridged height helper for mountain & foothill contours
double ridgeNoise(double x, double z, double seed) {
  double a = std::sin(x * 0.045 + seed * 1.7) * std::cos(z * 0.06 - seed * 0.8);
  double b = 0.52 * (1.0 - std::fabs(std::sin(x * 0.095 - z * 0.05 + seed * 3.1)));
  double c = 0.28 * (1.0 - std::fabs(std::sin(x * 0.21 + z * 0.14 + seed * 5.3)));
  double d = 0.14 * std::sin(x * 0.37 - z * 0.29 + seed);
  return std::max(0.0, a * 0.45 + b + c + d);
}

void addFramedPainting(N g, vec3 at, double w, double h, const std::string& frameCol, const std::string& bgCol, const std::string& accentCol, double rotY = 0.0) {
  N p = group();
  Mat frame = surf(frameCol, {.pattern = Pat::Planks, .w = 0.3, .h = 0.1, .rough = 0.65});
  Mat canvas = flatM(bgCol, 0.85);
  Mat art = flatM(accentCol, 0.80);
  p->add(slab({-w * 0.5, -h * 0.5, -0.025}, {w * 0.5, h * 0.5, 0.015}, frame));
  p->add(slab({-w * 0.42, -h * 0.42, 0.01}, {w * 0.42, h * 0.42, 0.024}, canvas));
  p->add(box({w * 0.36, h * 0.36, 0.012}, {-w * 0.1, 0.04, 0.028}, art));
  p->add(mesh(cylinderGeo(h * 0.14, h * 0.14, 0.014, 16), flatM("#f2c14e", 0.6), {w * 0.16, h * 0.08, 0.028}, euler(PI / 2, 0, 0)));
  p->pos = at;
  p->rot = euler(0, rotY, 0);
  g->add(p);
}

void addPottedPlant(N g, vec3 at, double scale = 1.0, double seed = 1.0) {
  N p = group();
  Mat pot = surf("#b86246", {.pattern = Pat::Paint, .rough = 0.72});
  Mat soil = flatM("#3b2a22", 0.96);
  Mat leaf = surf("#4c8236", {.pattern = Pat::None, .rough = 0.85, .emit = 0.22});
  Mat leafHi = surf("#68a044", {.pattern = Pat::None, .rough = 0.85, .emit = 0.24});
  double r = 0.19 * scale, h = 0.36 * scale;
  p->add(mesh(cylinderGeo(r, r * 0.72, h, 14), pot, {0, h * 0.5, 0}));
  p->add(mesh(cylinderGeo(r * 1.06, r * 1.02, h * 0.18, 14), pot, {0, h * 0.92, 0}));
  p->add(mesh(cylinderGeo(r * 0.92, r * 0.92, 0.02, 12), soil, {0, h * 0.98, 0}));
  rng rnd((int)(seed * 73 + 5));
  for (int i = 0; i < 9; i++) {
    double a = i * (2.0 * PI / 9.0) + rnd() * 0.3;
    double tilt = 0.28 + rnd() * 0.38;
    double l = (0.30 + rnd() * 0.24) * scale;
    vec3 tip{std::cos(a) * std::sin(tilt) * l, h + std::cos(tilt) * l, std::sin(a) * std::sin(tilt) * l};
    p->add(bar({0, h * 0.95, 0}, tip, 0.022 * scale, leaf, true));
    p->add(mesh(sphereGeo(0.11 * scale, 10, 8), (i % 2 == 0) ? leafHi : leaf, tip, euler(0, a, 0)));
  }
  p->pos = at;
  g->add(p);
}

void addWindowUnit(N g, vec3 center, double w, double h, double zFront, const std::string& trimCol, bool flowerBox, double rotY = 0.0) {
  N u = group();
  Mat trim = flatM(sunCal(trimCol, 0.85, 0.9), 0.75);
  Mat ink = flatM(INK, 0.85);
  Mat glass = surf("#7ca2c8", {.pattern = Pat::None, .rough = 0.18, .metal = 0.1, .emit = 0.24, .emitCol = "#ffe8b8", .env = 0.28});
  double zG = -0.06;
  u->add(slab({-w * 0.48, -h * 0.48, zG - 0.02}, {w * 0.48, h * 0.48, zG + 0.01}, glass));
  // Outer frame + sill + cross muntins
  double fw = 0.065;
  u->add(slab({-w * 0.52, h * 0.48, -0.10}, {w * 0.52, h * 0.55, 0.05}, trim));
  u->add(slab({-w * 0.56, -h * 0.55, -0.10}, {w * 0.56, -h * 0.47, 0.09}, trim));
  u->add(slab({-w * 0.52, -h * 0.48, -0.10}, {-w * 0.45, h * 0.48, 0.04}, trim));
  u->add(slab({w * 0.45, -h * 0.48, -0.10}, {w * 0.52, h * 0.48, 0.04}, trim));
  u->add(slab({-0.022, -h * 0.48, zG - 0.01}, {0.022, h * 0.48, zG + 0.03}, ink));
  u->add(slab({-w * 0.48, -0.022, zG - 0.01}, {w * 0.48, 0.022, zG + 0.03}, ink));
  if (flowerBox) {
    Mat boxM = surf("#6e4630", {.pattern = Pat::Planks, .w = 0.4, .h = 0.14});
    Mat foliage = flatM("#447a30", 0.9, 0.2);
    u->add(slab({-w * 0.46, -h * 0.68, 0.02}, {w * 0.46, -h * 0.54, 0.24}, boxM));
    for (int i = -1; i <= 1; i++) {
      u->add(mesh(sphereGeo(0.11, 8, 6), foliage, {i * w * 0.24, -h * 0.50, 0.13}));
      u->add(mesh(sphereGeo(0.04, 6, 6), flatM(i == 0 ? "#e85448" : "#f4c434", 0.8), {i * w * 0.24, -h * 0.42, 0.16}));
    }
  }
  u->pos = {center.x, center.y, zFront};
  u->rot = euler(0, rotY, 0);
  g->add(u);
}

void addDoorUnit(N g, vec3 bottomCenter, double w, double h, double zFront, const std::string& doorCol, const std::string& trimCol) {
  Mat trim = flatM(sunCal(trimCol, 0.86, 0.9));
  Mat door = surf(sunCal(doorCol, 0.78, 0.95), {.pattern = Pat::Paint, .rough = 0.62});
  Mat panel = flatM(sunCal(doorCol, 0.62, 0.95), 0.72);
  Mat brass = surf("#e2b444", {.pattern = Pat::None, .rough = 0.3, .metal = 0.8});
  Mat glass = surf("#a8cbe8", {.pattern = Pat::None, .rough = 0.2, .emit = 0.45, .emitCol = "#ffe8b4"});
  g->add(slab({bottomCenter.x - w * 0.56, bottomCenter.y, zFront - 0.08}, {bottomCenter.x + w * 0.56, bottomCenter.y + h + 0.08, zFront + 0.04}, trim));
  g->add(slab({bottomCenter.x - w * 0.47, bottomCenter.y + 0.02, zFront - 0.04}, {bottomCenter.x + w * 0.47, bottomCenter.y + h - 0.01, zFront + 0.05}, door));
  g->add(slab({bottomCenter.x - w * 0.28, bottomCenter.y + h * 0.54, zFront + 0.045}, {bottomCenter.x + w * 0.28, bottomCenter.y + h * 0.86, zFront + 0.06}, glass));
  g->add(slab({bottomCenter.x - w * 0.28, bottomCenter.y + 0.14, zFront + 0.045}, {bottomCenter.x + w * 0.28, bottomCenter.y + h * 0.42, zFront + 0.06}, panel));
  g->add(mesh(sphereGeo(0.045, 8, 6), brass, {bottomCenter.x + w * 0.34, bottomCenter.y + h * 0.46, zFront + 0.075}));
}

void addPitchedRoof(N g, double w, double d, double yBase, double peakH, const std::string& roofCol, const std::string& wallCol, const std::string& trimCol, Pat wallPat, bool chimney = true) {
  double overX = 0.38, overZ = 0.36;
  double hw = w * 0.5 + overX, hd = d * 0.5 + overZ;
  double slopeLen = std::hypot(w * 0.5 + overX, peakH);
  double angle = std::atan2(peakH, w * 0.5 + overX);

  Mat roofMat = surf(sunCal(roofCol, 0.72, 0.92), {.pattern = Pat::Brick, .w = 0.42, .h = 0.20, .rough = 0.88, .ink = 0.45, .bump = 0.08, .bumpScale = 12});
  Mat trimM = flatM(sunCal(trimCol, 0.86, 0.9));
  Mat wallM = surf(sunCal(wallCol, 0.76, 0.88), {.pattern = wallPat, .w = 1.2, .h = 0.22, .ink = 0.38});

  // Left and right sloped roof slabs
  vec3 leftC{-hw * 0.5, yBase + peakH * 0.5, 0};
  vec3 rightC{hw * 0.5, yBase + peakH * 0.5, 0};
  g->add(box({slopeLen, 0.14, hd * 2.0}, leftC, roofMat, {.rot = {0, 0, angle}}));
  g->add(box({slopeLen, 0.14, hd * 2.0}, rightC, roofMat, {.rot = {0, 0, -angle}}));
  // Ridge beam cap
  g->add(slab({-0.14, yBase + peakH - 0.04, -hd - 0.02}, {0.14, yBase + peakH + 0.12, hd + 0.02}, trimM));

  // Front & back triangular gable infills built directly with grid/mesh extrusion
  Shape tri;
  tri.moveTo(-w * 0.5, 0).lineTo(w * 0.5, 0).lineTo(0, peakH);
  Geo gEnd = extrudeGeo(tri, {.depth = d});
  g->add(mesh(gEnd, wallM, {0, yBase, -d * 0.5}));

  // Small attic circular vent / accent window on front gable
  if (peakH > 1.2) {
    g->add(mesh(cylinderGeo(0.32, 0.32, 0.08, 16), trimM, {0, yBase + peakH * 0.45, d * 0.5 + 0.01}, euler(PI / 2, 0, 0)));
    g->add(mesh(cylinderGeo(0.24, 0.24, 0.09, 16), flatM("#2a3242"), {0, yBase + peakH * 0.45, d * 0.5 + 0.015}, euler(PI / 2, 0, 0)));
  }

  if (chimney) {
    Mat brick = surf(sunCal("#8c3e32", 0.70, 0.86), {.pattern = Pat::Brick, .w = 0.38, .h = 0.14, .ink = 0.5});
    double cx = w * 0.24, cz = -d * 0.18;
    g->add(slab({cx - 0.34, yBase + peakH * 0.35, cz - 0.34}, {cx + 0.34, yBase + peakH + 0.85, cz + 0.34}, brick));
    g->add(slab({cx - 0.40, yBase + peakH + 0.82, cz - 0.40}, {cx + 0.40, yBase + peakH + 0.94, cz + 0.40}, trimM));
    g->add(mesh(cylinderGeo(0.11, 0.13, 0.26, 12), flatM("#6e362a"), {cx, yBase + peakH + 1.04, cz}));
  }
}

void addPicketFence(N g, double x0, double x1, double z, const std::string& col) {
  Mat fm = flatM(sunCal(col, 0.88, 0.9));
  double h = 0.92;
  g->add(slab({x0, 0.24, z - 0.03}, {x1, 0.31, z + 0.03}, fm));
  g->add(slab({x0, 0.68, z - 0.03}, {x1, 0.75, z + 0.03}, fm));
  for (double x = x0; x <= x1 + 0.01; x += 0.34) {
    g->add(slab({x - 0.045, 0.0, z - 0.025}, {x + 0.045, h, z + 0.025}, fm));
    g->add(mesh(coneGeo(0.064, 0.11, 4), fm, {x, h + 0.055, z}, euler(0, PI / 4, 0)));
  }
  for (double x : {x0, x1}) g->add(slab({x - 0.065, 0, z - 0.065}, {x + 0.065, h + 0.12, z + 0.065}, fm));
}
}  // namespace

// ================================================================== Mountain Range & Greenery
N mountainRange(const MountainOpt& o) {
  N root = group();
  const double W = o.width;

  // 1. Far high alpine rocky range (Pat::Rock) + snow ridge overlay
  auto peakHeight = [&](double u, double v) {
    double x = (u - 0.5) * W;
    double zBand = std::sin(v * PI);  // tapers cleanly to ground y=0 at front and back edges
    double shape = ridgeNoise(x, v * 28.0, o.seed);
    double macro = 0.55 + 0.45 * std::sin((u * 3.2 + o.seed * 0.3) * PI);
    return std::max(0.0, zBand * o.maxH * (0.28 + 0.82 * shape * macro));
  };

  Mat rockMat = surf(sunCal(o.rockCol, 0.74, 0.85), {.pattern = Pat::Rock, .w = 3.5, .h = 2.2, .rough = 0.96, .ink = 0.35, .bump = 0.25, .bumpScale = 6});
  Geo rockGeo = gridGeo(96, 22, [&](double u, double v) {
    double x = (u - 0.5) * W;
    double z = o.centerZ - v * 72.0;
    return vec3{x, peakHeight(u, v) - 0.25, z};
  });
  root->add(mesh(rockGeo, rockMat));

  // Snow cap layer slightly lifted where ridge climbs above 52% of maxH
  Mat snowMat = surf(sunCal(o.snowCol, 0.92, 0.8), {.pattern = Pat::Paint, .rough = 0.84, .ink = 0.15});
  Geo snowGeo = gridGeo(96, 22, [&](double u, double v) {
    double x = (u - 0.5) * W;
    double z = o.centerZ - v * 72.0;
    double h = peakHeight(u, v);
    double line = o.maxH * 0.50 + 3.2 * std::sin(u * 19.0 + o.seed);
    double y = (h > line) ? (h + 0.18) : (h - 2.2);
    return vec3{x, y, z};
  });
  root->add(mesh(snowGeo, snowMat));

  // 2. Lush emerald rolling foothills in front of rock mountains (Pat::Grass)
  Mat hillMat = surf(sunCal(o.grassCol, 0.84, 0.95), {.pattern = Pat::Grass, .w = 2.6, .h = 2.6, .rough = 0.95, .ink = 0.25, .emit = 0.12});
  Geo hillGeo = gridGeo(80, 14, [&](double u, double v) {
    double x = (u - 0.5) * W;
    double z = (o.centerZ + 22.0) - v * 36.0;
    double zBand = std::sin(v * PI);
    double h = zBand * (o.maxH * 0.34) * (0.45 + 0.55 * ridgeNoise(x * 1.4, v * 16.0, o.seed + 13.0));
    return vec3{x, std::max(-0.2, h - 0.2), z};
  });
  root->add(mesh(hillGeo, hillMat));

  return bake(root);
}

N pineTree(vec3 at, double h, double seed) {
  rng r((int)(seed * 97 + 13));
  N g = group();
  Mat bark = surf("#5c4032", {.pattern = Pat::Paint, .rough = 0.94, .bump = 0.2, .bumpScale = 18});
  Mat pDark = surf("#234926", {.pattern = Pat::None, .rough = 0.94, .emit = 0.28, .emitCol = "#527834"});
  Mat pMid = surf("#346530", {.pattern = Pat::None, .rough = 0.92, .emit = 0.30, .emitCol = "#729e44"});
  Mat pLit = surf("#4c8236", {.pattern = Pat::None, .rough = 0.90, .emit = 0.32, .emitCol = "#8ec050"});

  double trunkH = h * 0.42;
  g->add(mesh(cylinderGeo(0.05 * h * 0.35, 0.085 * h * 0.4, trunkH, 10), bark, {0, trunkH * 0.5, 0}));

  int tiers = 5;
  for (int i = 0; i < tiers; i++) {
    double f = i / double(tiers - 1);
    double coneR = h * lerp(0.28, 0.11, f) * (0.94 + r() * 0.12);
    double coneH = h * lerp(0.32, 0.23, f);
    double yC = h * lerp(0.32, 0.85, f);
    Mat cm = (i < 2) ? pDark : (i < 4) ? pMid : pLit;
    Geo c = coneGeo(coneR, coneH, 11);
    // Slightly crinkle rim vertices vertically for organic pine silhouette
    for (auto& v : c->v) {
      if (v.p[1] < 0) {
        double ang = std::atan2(v.p[2], v.p[0]);
        v.p[1] += (float)(0.04 * coneH * std::sin(ang * 5.0 + seed + i));
      }
    }
    g->add(mesh(c, cm, {0, yC, 0}, euler(0, r() * 6.28, 0)));
  }
  g->pos = at;
  return bake(g);
}

N shrubCluster(vec3 at, double s, double seed, bool flowers) {
  rng r((int)(seed * 61 + 19));
  N g = group();
  Mat leafA = surf("#3a6d2e", {.pattern = Pat::None, .rough = 0.92, .emit = 0.28});
  Mat leafB = surf("#528e3c", {.pattern = Pat::None, .rough = 0.90, .emit = 0.30});
  for (int i = 0; i < 6; i++) {
    double a = i * (2.0 * PI / 6.0) + r() * 0.4;
    double d = (0.28 + r() * 0.18) * s;
    double rad = (0.32 + r() * 0.16) * s;
    vec3 p{std::cos(a) * d, rad * 0.72, std::sin(a) * d};
    g->add(mesh(sphereGeo(rad, 10, 8), (i % 2 == 0) ? leafA : leafB, p));
    if (flowers) {
      const char* cols[] = {"#e85048", "#f4c838", "#f7eef2", "#d864a4"};
      Mat fl = flatM(cols[(i + (int)seed) & 3], 0.8, 0.2);
      for (int f = 0; f < 3; f++) {
        g->add(mesh(sphereGeo(0.055 * s, 6, 5), fl, p + vec3{(r() - 0.5) * rad * 0.9, rad * 0.55 + r() * 0.08 * s, (r() - 0.5) * rad * 0.9}));
      }
    }
  }
  g->pos = at;
  return bake(g);
}

// ================================================================== House Prefab Builder
N housePrefab(vec3 at, double turn, const HouseOpt& o) {
  N g = group();
  const double W = o.w, D = o.d;
  const double H = o.wallH * (o.style == HouseStyle::Cottage ? 1.05 : (double)o.floors);
  const Pat wallPat = (o.style == HouseStyle::Townhouse || o.style == HouseStyle::ShopCafe) ? Pat::Brick : Pat::Siding;
  Mat wallM = surf(sunCal(o.bodyCol, 0.76, 0.88), {.pattern = wallPat, .w = wallPat == Pat::Brick ? 0.42 : 1.2, .h = wallPat == Pat::Brick ? 0.14 : 0.22, .ink = 0.44});
  Mat stoneBase = surf(sunCal("#848078", 0.68, 0.8), {.pattern = Pat::Block, .w = 0.6, .h = 0.28, .ink = 0.5});
  Mat trimM = flatM(sunCal(o.trimCol, 0.88, 0.9));
  Mat porchM = surf(sunCal("#a69a88", 0.70, 0.85), {.pattern = Pat::Paving, .w = 0.6, .h = 0.6, .ink = 0.35});

  // Stone foundation plinth so house sits firmly anchored at ground y=0
  g->add(slab({-W * 0.51, 0.0, -D * 0.51}, {W * 0.51, 0.26, D * 0.51}, stoneBase));

  // Cutout front facade with window & door holes
  std::vector<std::array<double, 4>> holes;
  double doorX = (o.style == HouseStyle::GarageHome) ? -W * 0.24 : (o.style == HouseStyle::ShopCafe ? W * 0.22 : 0.0);
  double doorH = 2.22, doorW = 1.08;
  holes.push_back({doorX - doorW * 0.45, 0.28, doorX + doorW * 0.45, 0.28 + doorH - 0.08});

  // First floor windows + garage door / shopfront (strictly interior to [yBase, yBase + H] for clean triangulation)
  if (o.style == HouseStyle::GarageHome) {
    holes.push_back({W * 0.04, 0.30, W * 0.40, 2.45});
  } else if (o.style == HouseStyle::ShopCafe) {
    holes.push_back({-W * 0.42, 0.75, W * 0.06, 2.55});
  } else {
    for (double wx : {-W * 0.28, W * 0.28}) {
      if (std::fabs(wx - doorX) > 1.2) holes.push_back({wx - 0.62, 1.05, wx + 0.62, 2.38});
    }
  }

  // Second floor windows (when 2-story)
  if (o.floors >= 2 && o.style != HouseStyle::Cottage) {
    double wy0 = o.wallH + 0.85, wy1 = o.wallH + 2.22;
    for (double wx : {-W * 0.28, 0.0, W * 0.28}) holes.push_back({wx - 0.56, wy0, wx + 0.56, wy1});
  }

  double yBase = 0.26;
  g->add(wall(-W * 0.5, W * 0.5, yBase, yBase + H, D * 0.5, holes, 0.28, wallM));
  // Side & rear walls
  g->add(slab({-W * 0.5, yBase, -D * 0.5}, {-W * 0.5 + 0.28, yBase + H, D * 0.5 - 0.28}, wallM));
  g->add(slab({W * 0.5 - 0.28, yBase, -D * 0.5}, {W * 0.5, yBase + H, D * 0.5 - 0.28}, wallM));
  g->add(slab({-W * 0.5, yBase, -D * 0.5}, {W * 0.5, yBase + H, -D * 0.5 + 0.28}, wallM));

  // Side windows for 3D depth around house
  for (double sx : {-1.0, 1.0}) {
    addWindowUnit(g, {sx * (W * 0.5 + 0.03), yBase + 1.45, 0.0}, 1.25, 1.28, 0.0, o.trimCol, false, sx * PI / 2.0);
  }

  // Front windows & trim casings
  if (o.style == HouseStyle::GarageHome) {
    Mat gDoor = surf(sunCal(o.trimCol, 0.84, 0.9), {.pattern = Pat::Siding, .w = 2.6, .h = 0.45, .ink = 0.5});
    g->add(slab({W * 0.04, 0.26, D * 0.5 - 0.14}, {W * 0.40, 2.45, D * 0.5 - 0.02}, gDoor));
    g->add(slab({W * 0.02, 2.45, D * 0.5 - 0.08}, {W * 0.42, 2.58, D * 0.5 + 0.06}, trimM));
  } else if (o.style == HouseStyle::ShopCafe) {
    addWindowUnit(g, {-W * 0.18, 1.65, D * 0.5 - 0.02}, W * 0.46, 1.75, D * 0.5 - 0.02, o.trimCol, true);
    g->add(awning({.x = -W * 0.46, .y = 2.85, .w = W * 0.92, .out = 1.25, .drop = 0.65, .col = o.roofCol, .col2 = o.trimCol}));
    g->add(menuBoard({-W * 0.36, 0.0, D * 0.5 + 1.2}, 0.25, "CAFE", "FRESH"));
  } else {
    for (double wx : {-W * 0.28, W * 0.28}) {
      if (std::fabs(wx - doorX) > 1.2) {
        bool flw = (o.style == HouseStyle::Cottage || o.style == HouseStyle::Craftsman);
        addWindowUnit(g, {wx, 1.71, D * 0.5 - 0.01}, 1.24, 1.33, D * 0.5 - 0.01, o.trimCol, flw);
      }
    }
  }
  if (o.floors >= 2 && o.style != HouseStyle::Cottage) {
    double wy = o.wallH + 1.54;
    for (double wx : {-W * 0.28, 0.0, W * 0.28}) addWindowUnit(g, {wx, wy, D * 0.5 - 0.01}, 1.12, 1.37, D * 0.5 - 0.01, o.trimCol, o.style == HouseStyle::Townhouse);
  }

  // Front door + porch stoop + steps + glowing porch lantern
  addDoorUnit(g, {doorX, yBase, D * 0.5 - 0.01}, doorW, doorH, D * 0.5 - 0.01, o.accentCol, o.trimCol);
  g->add(slab({doorX - 1.15, 0.0, D * 0.5}, {doorX + 1.15, 0.26, D * 0.5 + 1.25}, porchM));
  g->add(slab({doorX - 0.85, 0.0, D * 0.5 + 1.25}, {doorX + 0.85, 0.14, D * 0.5 + 1.68}, porchM));
  // Glowing brass porch lantern next to front door
  g->add(mesh(boxGeo(0.18, 0.26, 0.18), surf("#ffe8a6", {.pattern = Pat::None, .emit = 1.6}), {doorX + 0.72, 2.05, D * 0.5 + 0.09}));

  // Craftsman/Cottage porch pillars & canopy
  if (o.style == HouseStyle::Craftsman || o.style == HouseStyle::Cottage) {
    double pw = (o.style == HouseStyle::Craftsman) ? W * 0.44 : 1.15;
    double px0 = doorX - pw * 0.5 + (o.style == HouseStyle::Craftsman ? 0.4 : 0.0);
    double px1 = doorX + pw * 0.5 + (o.style == HouseStyle::Craftsman ? 0.4 : 0.0);
    g->add(slab({px0 - 0.25, yBase + 2.45, D * 0.5}, {px1 + 0.25, yBase + 2.66, D * 0.5 + 1.38}, trimM));
    for (double px : {px0, px1}) {
      g->add(slab({px - 0.15, 0.26, D * 0.5 + 1.02}, {px + 0.15, 1.05, D * 0.5 + 1.32}, stoneBase));
      g->add(slab({px - 0.08, 1.05, D * 0.5 + 1.09}, {px + 0.08, yBase + 2.48, D * 0.5 + 1.25}, trimM));
    }
  }

  // Roof architecture per HouseStyle
  double yTop = yBase + H;
  if (o.style == HouseStyle::ModernVilla) {
    Mat deck = surf(sunCal(o.accentCol, 0.72, 0.9), {.pattern = Pat::Planks, .w = 1.4, .h = 0.22});
    g->add(slab({-W * 0.55, yTop, -D * 0.54}, {W * 0.55, yTop + 0.34, D * 0.56}, trimM));
    // Warm cedar architectural band between floors (never covering windows/door!)
    g->add(slab({-W * 0.51, yBase + o.wallH - 0.18, D * 0.49}, {W * 0.51, yBase + o.wallH + 0.16, D * 0.54}, deck));
    for (double x = -W * 0.45; x <= W * 0.45; x += 0.55) g->add(slab({x - 0.04, yTop + 0.06, D * 0.5}, {x + 0.04, yTop + 0.16, D * 0.5 + 1.15}, deck));
  } else if (o.style == HouseStyle::Townhouse || o.style == HouseStyle::ShopCafe) {
    g->add(slab({-W * 0.52, yTop, -D * 0.52}, {W * 0.52, yTop + 0.45, D * 0.53}, wallM));
    g->add(slab({-W * 0.55, yTop + 0.42, -D * 0.55}, {W * 0.55, yTop + 0.62, D * 0.56}, trimM));
  } else {
    double peakH = (o.style == HouseStyle::Cottage) ? 2.85 : 2.25;
    addPitchedRoof(g, W, D, yTop, peakH, o.roofCol, o.bodyCol, o.trimCol, wallPat, true);
  }

  // Driveway & decorative white picket fence
  if (o.driveway) {
    double dx = (o.style == HouseStyle::GarageHome) ? W * 0.22 : (W * 0.5 - 1.35);
    g->add(slab({dx - 1.35, 0.01, D * 0.5}, {dx + 1.35, 0.08, D * 0.5 + 4.4}, porchM));
  }
  if (o.fence) {
    double fz = D * 0.5 + 3.9;
    addPicketFence(g, -W * 0.52, doorX - 0.9, fz, o.trimCol);
    addPicketFence(g, doorX + 0.9, W * 0.5 - (o.driveway ? 2.75 : -0.45), fz, o.trimCol);
  }

  g->pos = at;
  g->rot = euler(0, turn, 0);
  return bake(g);
}

// ================================================================== Mountain-Valley Subdivision Town
N subdivision(const SubdivisionOpt& o) {
  N world = group();
  const double len = o.toX - o.fromX;
  const double cx = (o.fromX + o.toX) * 0.5;
  const double halfR = o.roadW * 0.5;

  // 1. Wide rolling green valley grass terrain + road asphalt + kerbed sidewalks
  Mat grassM = surf("#5e8a38", {.pattern = Pat::Grass, .w = 2.4, .h = 2.4, .rough = 0.96, .ink = 0.22, .emit = 0.10});
  world->add(plane(320.0, 260.0, grassM, {cx, -0.02, -40.0}, {-PI / 2.0, 0, 0}));

  world->add(asphalt(o.fromX - 40.0, -halfR, o.toX + 40.0, halfR, 0.0));
  world->add(pavement(o.fromX - 30.0, -halfR - o.walkW, o.toX + 30.0, -halfR, 1.0));
  world->add(pavement(o.fromX - 30.0, halfR, o.toX + 30.0, halfR + o.walkW, 1.0));

  // Road center dashed markings + crosswalks
  world->add(roadLine({o.fromX - 20.0, 0.0}, {o.toX + 20.0, 0.0}, 0.15, "#f0d46c", 2.8, 3.0));
  world->add(zebra(-2.0, 2.0, -halfR + 0.4, halfR - 0.4));

  // 2. Mountain range backdrop behind northern hillside (tall alpine peaks + foothills)
  if (o.includeMountains) {
    world->add(mountainRange({.centerZ = -58.0, .width = 340.0, .maxH = 68.0, .seed = (double)o.seed}));
  }

  // 3. Curated palette & architectural mix across both sides of Main Street
  struct Plot { HouseStyle style; std::string body, roof, trim, accent; double w, d; int floors; };
  std::vector<Plot> lots = {
      {HouseStyle::Cottage,     "#eee4cf", "#a43d32", "#f7f3ea", "#3b6c54", 7.8, 7.0, 1},
      {HouseStyle::GarageHome,  "#c6d5de", "#485260", "#f6f2e8", "#d95638", 9.6, 7.6, 2},
      {HouseStyle::Craftsman,   "#7a9176", "#5e3d2b", "#f3ead4", "#8a4630", 8.6, 7.4, 2},
      {HouseStyle::ModernVilla, "#f0ece2", "#3a424d", "#faf7f0", "#b87442", 9.0, 7.2, 2},
      {HouseStyle::ShopCafe,    "#b55342", "#c8232a", "#f4ecd8", "#2d4c3e", 8.4, 7.8, 2},
  };

  rng rnd(o.seed * 31 + 3);
  for (int side : {-1, 1}) {
    double curX = o.fromX + 4.0;
    int idx = (side < 0) ? 0 : 2;
    while (curX + 9.0 <= o.toX - 2.0) {
      const Plot& P = lots[idx % lots.size()];
      // Leave center-north overlook lot (idx == 3 on side < 0) as an open Mountain View Park vista!
      if (side < 0 && idx == 3) {
        addPicketFence(world, curX + 0.4, curX + P.w - 0.4, -(halfR + o.walkW + 2.2), "#f5f0e4");
        world->add(bench({curX + P.w * 0.5, WALK_Y, -(halfR + o.walkW - 0.55)}, 0.0));
        if (o.includeGreenery) {
          world->add(shrubCluster({curX + 1.4, 0.0, -(halfR + o.walkW + 1.4)}, 0.95, 71, true));
          world->add(shrubCluster({curX + P.w - 1.4, 0.0, -(halfR + o.walkW + 1.4)}, 0.95, 77, true));
          world->add(pineTree({curX + 1.2, 0.0, -(halfR + o.walkW + 9.5)}, 7.2, 81));
          world->add(pineTree({curX + P.w - 1.2, 0.0, -(halfR + o.walkW + 10.5)}, 6.8, 82));
        }
        curX += P.w + 4.8;
        idx++;
        continue;
      }
      double faceTurn = (side < 0) ? 0.0 : PI;
      double lotZ = side * (halfR + o.walkW + P.d * 0.5 + 4.4);
      HouseOpt ho;
      ho.style = P.style;
      ho.w = P.w;
      ho.d = P.d;
      ho.floors = P.floors;
      ho.bodyCol = P.body;
      ho.roofCol = P.roof;
      ho.trimCol = P.trim;
      ho.accentCol = P.accent;
      ho.driveway = (P.style != HouseStyle::ShopCafe);
      ho.fence = (P.style != HouseStyle::ShopCafe && P.style != HouseStyle::ModernVilla);
      ho.seed = curX + side * 7.0;
      world->add(housePrefab({curX + P.w * 0.5, 0.0, lotZ}, faceTurn, ho));

      // Yard trees, flower shrubs, mailboxes & street lamps along sidewalks
      double yardZ = side * (halfR + o.walkW + 1.8);
      if (o.includeGreenery) {
        if ((idx % 2) == 0) world->add(pineTree({curX - 1.2, 0.0, yardZ + side * 2.2}, 6.2 + rnd() * 2.2, std::abs(idx * 17 + side * 11) + 1));
        else world->add(tree({curX - 1.2, 0.0, yardZ + side * 2.0}, {.h = 5.4 + rnd() * 1.4, .seed = std::abs(idx * 3.1 + side) + 1.0, .detail = 0.7}));
        world->add(shrubCluster({curX + P.w * 0.25, 0.0, yardZ + side * 1.2}, 0.9 + rnd() * 0.35, std::abs(idx * 5 + side) + 1, true));
      }
      double curbZ = side * (halfR + 0.65);
      if ((idx % 2) == 1 && !(side < 0 && idx == 3)) world->add(streetLamp({curX, WALK_Y, curbZ}, side < 0 ? 0.0 : PI, 6.4));
      if ((idx % 3) == 0) world->add(letterBox({curX + P.w * 0.55, WALK_Y, curbZ + side * 0.5}, side < 0 ? 0.0 : PI));
      if (idx == 1 && side < 0) world->add(hydrant({curX + P.w + 0.6, WALK_Y, curbZ}));

      curX += P.w + 4.8;
      idx++;
    }
  }

  // 4. Deep valley pine & deciduous forest grove behind the northern houses leading up to mountain foothills
  if (o.includeGreenery) {
    for (int i = 0; i < 28; i++) {
      double fx = lerp(o.fromX - 24.0, o.toX + 24.0, i / 27.0) + (rnd() - 0.5) * 3.5;
      double fz = -20.5 - rnd() * 18.0;
      double h = 6.5 + rnd() * 4.2;
      if ((i % 3) == 0) world->add(tree({fx, 0.0, fz}, {.h = h * 0.85, .seed = 40 + i * 2.3, .detail = 0.45}));
      else world->add(pineTree({fx, 0.0, fz}, h, 100 + i));
    }
  }

  return world;
}

// ================================================================== Cozy Furnished Indoor Room Prefabs
N indoorRoom(World* w, const RoomOpt& o) {
  N room = group();
  const double W = o.w, D = o.d, H = o.h;
  const double hw = W * 0.5, hd = D * 0.5;

  Mat floorM = surf(o.floorCol, {.pattern = Pat::Planks, .w = 1.2, .h = 0.16, .rough = 0.45, .ink = 0.42});
  Mat wallM = surf(o.wallCol, {.pattern = Pat::Paint, .rough = 0.88, .ink = 0.25});
  Mat wainsM = surf(o.trimCol, {.pattern = Pat::Siding, .w = 0.8, .h = 0.24, .rough = 0.65, .ink = 0.35});
  Mat trimM = flatM(o.trimCol, 0.72);
  Mat woodDark = surf("#5a3e2b", {.pattern = Pat::Planks, .w = 0.8, .h = 0.16, .rough = 0.55});
  Mat accentM = surf(o.accentCol, {.pattern = Pat::Paint, .rough = 0.82});

  // Floor + ceiling + side walls (extend floor/ceiling toward +z camera so portrait edges never expose sky)
  room->add(slab({-hw, -0.15, -hd}, {hw, 0.0, hd + 2.2}, floorM));
  room->add(slab({-hw - 0.1, H, -hd - 0.1}, {hw + 0.1, H + 0.18, hd + 2.2}, trimM));
  room->add(slab({-hw - 0.2, 0.0, -hd}, {-hw, H, hd}, wallM));
  room->add(slab({hw, 0.0, -hd}, {hw + 0.2, H, hd}, wallM));

  // Back wall (-hd) with optional scenic cutout window
  std::vector<std::array<double, 4>> winHole;
  if (o.windowView) {
    winHole.push_back({-1.35, 0.95, 1.35, 2.52});
  }
  room->add(wall(-hw, hw, 0.0, H, -hd, winHole, 0.22, wallM));

  // Baseboards, wainscoting & crown molding around the room
  double dadoH = 0.92;
  room->add(slab({-hw + 0.01, 0.0, -hd + 0.01}, {hw - 0.01, dadoH, -hd + 0.04}, wainsM));
  room->add(slab({-hw + 0.01, dadoH, -hd + 0.01}, {hw - 0.01, dadoH + 0.07, -hd + 0.06}, trimM));
  room->add(slab({-hw + 0.01, H - 0.12, -hd + 0.01}, {hw - 0.01, H, -hd + 0.08}, trimM));
  for (double sx : {-1.0, 1.0}) {
    double x0 = sx < 0 ? -hw : hw - 0.05;
    room->add(slab({x0, 0.0, -hd}, {x0 + 0.05, 0.14, hd}, trimM));
    room->add(slab({x0, H - 0.12, -hd}, {x0 + 0.06, H, hd}, trimM));
  }

  // Real window frame + curtains + exterior mountain/pine vista outside back wall!
  if (o.windowView) {
    Mat glass = surf("#cde4f8", {.pattern = Pat::None, .rough = 0.1, .opacity = 0.22, .blend = Blend::Alpha, .depthWrite = false});
    room->add(slab({-1.36, 0.94, -hd - 0.12}, {1.36, 2.53, -hd - 0.09}, glass));
    room->add(slab({-1.42, 0.88, -hd - 0.18}, {1.42, 0.96, -hd + 0.08}, trimM));
    room->add(slab({-1.42, 2.51, -hd - 0.18}, {1.42, 2.59, -hd + 0.06}, trimM));
    room->add(slab({-0.025, 0.94, -hd - 0.12}, {0.025, 2.53, -hd - 0.06}, trimM));
    room->add(slab({-1.36, 1.72, -hd - 0.12}, {1.36, 1.76, -hd - 0.06}, trimM));
    // Draped fabric curtains framing both sides
    Mat curt = surf(o.accentCol, {.pattern = Pat::Paint, .rough = 0.92});
    room->add(slab({-1.56, 0.35, -hd + 0.03}, {-1.05, 2.66, -hd + 0.14}, curt));
    room->add(slab({1.05, 0.35, -hd + 0.03}, {1.56, 2.66, -hd + 0.14}, curt));
    room->add(bar({-1.66, 2.68, -hd + 0.09}, {1.66, 2.68, -hd + 0.09}, 0.04, woodDark, true));

    // Real outside courtyard pines & snow-capped distant mountain peak visible cleanly through window glass!
    room->add(pineTree({-1.15, -0.3, -hd - 4.4}, 4.4, o.seed + 2.0));
    room->add(pineTree({1.25, -0.3, -hd - 5.2}, 4.8, o.seed + 5.0));
    room->add(mountainRange({.centerZ = -hd - 24.0, .width = 80.0, .maxH = 22.0, .seed = o.seed}));
  }

  // Soft ceiling chandelier glow fixture
  room->add(mesh(cylinderGeo(0.03, 0.03, 0.38, 10), woodDark, {0, H - 0.19, -0.4}));
  room->add(mesh(cylinderGeo(0.18, 0.32, 0.24, 16), flatM("#fff4d2", 0.5, 1.5), {0, H - 0.42, -0.4}));
  if (w) {
    w->lamps.push_back({{0, H - 0.55, -0.4}, hex("#ffdca8"), 1.35, 10.0});
  }

  // Woven central area rug
  Mat rugM = surf(o.style == RoomStyle::KidsNursery ? "#f2d680" : "#d8ccb8", {.pattern = Pat::Paint, .rough = 0.96, .bump = 0.22, .bumpScale = 24});
  room->add(slab({-2.0, 0.0, -1.5}, {2.0, 0.025, 1.5}, rugM));
  room->add(slab({-1.82, 0.005, -1.32}, {1.82, 0.030, 1.32}, surf(o.accentCol, {.pattern = Pat::Paint, .rough = 0.96})));
  room->add(slab({-1.64, 0.008, -1.14}, {1.64, 0.034, 1.14}, rugM));

  // Style-specific interior furnishings
  switch (o.style) {
    case RoomStyle::LivingRoom: {
      // Plush 3-seat sofa along left/rear + throw cushions
      Mat sofaM = surf(o.accentCol, {.pattern = Pat::Paint, .rough = 0.88});
      Mat cushion = flatM("#e89a56", 0.85);
      double sz = -hd + 1.05;
      room->add(slab({-1.45, 0.12, sz - 0.42}, {1.45, 0.44, sz + 0.44}, sofaM, {.r = 0.04}));
      room->add(slab({-1.45, 0.44, sz - 0.42}, {1.45, 0.96, sz - 0.20}, sofaM, {.r = 0.04}));
      for (double sx : {-1.34, 1.34}) {
        room->add(slab({sx - 0.14, 0.12, sz - 0.42}, {sx + 0.14, 0.68, sz + 0.44}, sofaM, {.r = 0.04}));
      }
      for (double cx : {-0.92, 0.92}) room->add(box({0.38, 0.36, 0.14}, {cx, 0.58, sz - 0.06}, cushion, {.r = 0.04, .rot = {-0.2, cx * 0.2, 0}}));
      // Oak coffee table + mugs + open book
      room->add(slab({-0.85, 0.36, 0.15}, {0.85, 0.42, 0.88}, woodDark, {.r = 0.02}));
      for (double lx : {-0.74, 0.74}) for (double lz : {0.22, 0.80}) room->add(slab({lx - 0.03, 0, lz - 0.03}, {lx + 0.03, 0.36, lz + 0.03}, woodDark));
      room->add(mesh(cylinderGeo(0.05, 0.045, 0.11, 12), flatM("#f7f4ec", 0.3), {-0.24, 0.475, 0.48}));
      room->add(slab({0.10, 0.42, 0.38}, {0.42, 0.46, 0.64}, flatM("#c84a3c", 0.75)));
      // Bookcase on left wall filled with colorful books + indoor plant + floor lamp on right
      double bx = -hw + 0.38;
      room->add(slab({bx - 0.28, 0, -1.6}, {bx + 0.28, 2.05, -0.3}, woodDark));
      const char* bookCols[] = {"#c9483c", "#3a6ca8", "#e0a832", "#4e8a4c", "#7a4a92"};
      for (int s = 0; s < 4; s++) {
        double sy = 0.35 + s * 0.44;
        room->add(slab({bx - 0.24, sy, -1.55}, {bx + 0.30, sy + 0.04, -0.35}, woodDark));
        for (int b = 0; b < 6; b++) {
          double bh = 0.22 + (b % 3) * 0.04;
          room->add(slab({bx - 0.16, sy + 0.04, -1.48 + b * 0.16}, {bx + 0.22, sy + 0.04 + bh, -1.36 + b * 0.16}, flatM(bookCols[(s + b) % 5])));
        }
      }
      addPottedPlant(room, {std::min(2.15, hw - 0.65), 0.0, -hd + 0.78}, 1.25, o.seed);
      // Tall floor lamp in right corner
      room->add(mesh(cylinderGeo(0.025, 0.025, 1.65, 10), flatM("#242834", 0.4), {hw - 0.6, 0.825, 0.3}));
      room->add(mesh(cylinderGeo(0.18, 0.26, 0.32, 14), flatM("#fff2c8", 0.6, 1.4), {hw - 0.6, 1.72, 0.3}));
      if (w) w->lamps.push_back({{hw - 0.6, 1.75, 0.3}, hex("#ffd698"), 0.9, 7.0});
      addFramedPainting(room, {-2.1, 1.95, -hd + 0.03}, 0.86, 0.64, "#5c3f28", "#e8dfc8", "#3a6ea8");
      addFramedPainting(room, {2.1, 1.95, -hd + 0.03}, 0.86, 0.64, "#5c3f28", "#e8dfc8", "#d95844");
      break;
    }

    case RoomStyle::Kitchen: {
      Mat counterTop = surf("#f0ece4", {.pattern = Pat::Speckle, .rough = 0.3});
      Mat cab = surf(o.accentCol, {.pattern = Pat::Paint, .rough = 0.65});
      Mat steel = surf("#b8c0cc", {.pattern = Pat::Metal, .rough = 0.25, .metal = 0.85, .env = 0.35});
      // Left wall cabinetry + stove + upper cabinets + fridge
      room->add(slab({-hw, 0, -hd + 0.2}, {-hw + 0.72, 0.90, 1.2}, cab));
      room->add(slab({-hw, 0.90, -hd + 0.2}, {-hw + 0.76, 0.96, 1.22}, counterTop));
      room->add(slab({-hw, 1.65, -hd + 0.2}, {-hw + 0.42, 2.45, 0.9}, cab));
      room->add(slab({hw - 0.95, 0, -hd + 0.2}, {hw - 0.15, 2.05, -hd + 0.98}, steel, {.r = 0.03}));
      // Dining table + 4 chairs in center
      room->add(slab({-0.85, 0.74, -0.35}, {0.85, 0.80, 0.75}, woodDark));
      for (double lx : {-0.75, 0.75}) for (double lz : {-0.25, 0.65}) room->add(slab({lx - 0.03, 0, lz - 0.03}, {lx + 0.03, 0.74, lz + 0.03}, woodDark));
      for (double cx : {-0.45, 0.45}) for (double cz : {-0.62, 1.02}) {
        room->add(slab({cx - 0.20, 0.42, cz - 0.18}, {cx + 0.20, 0.46, cz + 0.18}, woodDark));
        room->add(slab({cx - 0.18, 0.46, cz + (cz < 0 ? -0.18 : 0.14)}, {cx + 0.18, 0.92, cz + (cz < 0 ? -0.14 : 0.18)}, woodDark));
        room->add(slab({cx - 0.16, 0, cz - 0.16}, {cx + 0.16, 0.42, cz - 0.12}, woodDark));
      }
      room->add(mesh(cylinderGeo(0.20, 0.12, 0.12, 12), flatM("#e6e0d4"), {0, 0.86, 0.2}));
      addPottedPlant(room, {hw - 0.55, 0.0, 0.7}, 0.9, o.seed);
      break;
    }

    case RoomStyle::Bedroom: {
      // Upholstered bed centered cleanly against left-rear or center + nightstands + dresser
      Mat quilt = surf(o.accentCol, {.pattern = Pat::Paint, .rough = 0.88});
      Mat sheet = flatM("#f6f2ea", 0.85);
      double bz = -hd + 1.15;
      room->add(slab({-1.0, 0.10, bz - 0.95}, {1.0, 0.46, bz + 0.95}, woodDark));
      room->add(slab({-1.04, 0.46, bz - 1.0}, {1.04, 1.25, bz - 0.86}, woodDark, {.r = 0.04}));
      room->add(slab({-0.94, 0.46, bz - 0.85}, {0.94, 0.66, bz + 0.90}, sheet, {.r = 0.04}));
      room->add(slab({-0.96, 0.48, bz - 0.15}, {0.96, 0.70, bz + 0.92}, quilt, {.r = 0.04}));
      for (double px : {-0.44, 0.44}) room->add(slab({px - 0.34, 0.66, bz - 0.78}, {px + 0.34, 0.82, bz - 0.36}, flatM("#ffffff"), {.r = 0.05}));
      for (double nx : {-1.45, 1.45}) {
        room->add(slab({nx - 0.26, 0, bz - 0.85}, {nx + 0.26, 0.56, bz - 0.35}, woodDark));
        room->add(mesh(cylinderGeo(0.11, 0.16, 0.22, 12), flatM("#ffe8b0", 0.5, 1.4), {nx, 0.75, bz - 0.60}));
      }
      addFramedPainting(room, {2.1, 1.9, -hd + 0.03}, 0.9, 0.65, "#5c3f28", "#f3ead8", "#d86b54");
      break;
    }

    case RoomStyle::KidsNursery: {
      // Toy cubby shelf + stacked colorful wooden blocks + toddler bed + play table
      Mat birch = surf("#d9b482", {.pattern = Pat::Planks, .w = 0.8, .h = 0.14, .rough = 0.6});
      double bx = -hw + 0.42;
      room->add(slab({bx - 0.28, 0, -1.65}, {bx + 0.28, 1.45, -0.15}, birch));
      const char* blk[] = {"#e85048", "#3a78c8", "#f2c144", "#54a24c"};
      for (int i = 0; i < 4; i++) {
        room->add(slab({bx - 0.14, 0.96 + i * 0.15, -0.75}, {bx + 0.02, 1.10 + i * 0.15, -0.59}, flatM(blk[i])));
      }
      // Cozy pastel kid bed on right side
      double kz = -hd + 1.05;
      room->add(slab({0.85, 0.12, kz - 0.75}, {2.45, 0.45, kz + 0.65}, birch));
      room->add(slab({0.90, 0.45, kz - 0.70}, {2.40, 0.66, kz + 0.60}, flatM("#9bd8f0")));
      room->add(slab({0.92, 0.66, kz - 0.64}, {1.35, 0.80, kz + 0.54}, flatM("#ffffff"), {.r = 0.04}));
      // Play table + stools center-front
      room->add(mesh(cylinderGeo(0.54, 0.54, 0.06, 20), birch, {-0.15, 0.52, 0.15}));
      room->add(mesh(cylinderGeo(0.05, 0.05, 0.52, 10), flatM("#e85048"), {-0.15, 0.26, 0.15}));
      room->add(mesh(cylinderGeo(0.18, 0.18, 0.30, 12), flatM("#3a78c8"), {-0.85, 0.15, 0.15}));
      room->add(mesh(cylinderGeo(0.18, 0.18, 0.30, 12), flatM("#f2c144"), {0.55, 0.15, 0.15}));
      addFramedPainting(room, {-2.1, 1.9, -hd + 0.03}, 0.8, 0.6, "#f7f3ea", "#a8d8f8", "#f2c144");
      addPottedPlant(room, {hw - 0.55, 0.0, 0.9}, 0.85, o.seed);
      break;
    }
  }

  return bake(room);
}

}  // namespace studio::env
