// Implementation of recurring PapaBear's Town drama cast & inked props.
#include "series_cast.h"

namespace studio::cast {

RigSpec presetArthurRig() {
  RigSpec r = presetGusRig();
  r.name = "arthur_rig";
  r.scale = 0.96;
  r.headShape = HeadShape::Oval;
  r.hair = HairStyle::SideSweep;
  r.hairCol = "#d4d2dc";
  r.hairDark = "#9c9aa8";
  r.hairHi = "#f6f5fa";
  r.eyewear = Eyewear::RoundGlasses;
  r.eyewearCol = "#6a5438";
  r.facialHair = FacialHair::Moustache;
  r.upper = UpperStyle::Vest;
  r.shoulder = ShoulderStyle::Sloped;
  r.sleeve = SleeveStyle::Long;
  r.topCol = "#7d5c42";
  r.topShade = "#543c29";
  r.topAccent = "#efe7d6";
  r.trimCol = "#d6a444";
  r.lower = LowerStyle::Jeans;
  r.lowerCol = "#3c4b68";
  r.lowerShade = "#273348";
  r.shoes = ShoeStyle::Loafers;
  r.shoeCol = "#4f3224";
  return r;
}

RigSpec presetClaireRig() {
  RigSpec r = presetIvyRig();
  r.name = "claire_rig";
  r.scale = 0.97;
  r.headShape = HeadShape::Oval;
  r.hair = HairStyle::LongWavy;
  r.hairCol = "#8c422c";
  r.hairDark = "#562418";
  r.hairHi = "#be6446";
  r.upper = UpperStyle::Cardigan;
  r.shoulder = ShoulderStyle::Sloped;
  r.sleeve = SleeveStyle::Rolled;
  r.topCol = "#38688c";
  r.topShade = "#244762";
  r.topAccent = "#f8f4ea";
  r.trimCol = "#e6b85c";
  r.lower = LowerStyle::PleatedSkirt;
  r.lowerCol = "#2c3448";
  r.lowerShade = "#1d2232";
  r.shoes = ShoeStyle::Heels;
  r.shoeCol = "#5a2f34";
  return r;
}

RigSpec presetEvelynRig() {
  RigSpec r = presetIvyRig();
  r.name = "evelyn_rig";
  r.scale = 0.94;
  r.headShape = HeadShape::Round;
  r.hair = HairStyle::Bun;
  r.hairCol = "#dcd8e2";
  r.hairDark = "#a8a3b4";
  r.hairHi = "#ffffff";
  r.eyewear = Eyewear::RoundGlasses;
  r.eyewearCol = "#8c6b3e";
  r.upper = UpperStyle::Cardigan;
  r.shoulder = ShoulderStyle::Rounded;
  r.sleeve = SleeveStyle::Long;
  r.topCol = "#8f6aa4";
  r.topShade = "#5d4270";
  r.topAccent = "#f7f2e8";
  r.trimCol = "#f0c869";
  r.lower = LowerStyle::Skirt;
  r.lowerCol = "#3f3b52";
  r.lowerShade = "#282538";
  r.shoes = ShoeStyle::SlipOns;
  r.shoeCol = "#363b48";
  return r;
}

RigSpec presetSamRig() {
  RigSpec r = presetMaxRig();
  r.name = "sam_rig";
  r.scale = 1.01;
  r.headShape = HeadShape::Square;
  r.hair = HairStyle::Quiff;
  r.hairCol = "#2a262c";
  r.hairDark = "#141218";
  r.hairHi = "#564e5c";
  r.eyewear = Eyewear::SquareGlasses;
  r.eyewearCol = "#2a303e";
  r.upper = UpperStyle::DressShirt;
  r.shoulder = ShoulderStyle::Square;
  r.sleeve = SleeveStyle::Long;
  r.topCol = "#d8e6f2";
  r.topShade = "#a2bbd4";
  r.topAccent = "#ffffff";
  r.trimCol = "#3a5680";
  r.lower = LowerStyle::Pants;
  r.lowerCol = "#262e42";
  r.lowerShade = "#171c2b";
  r.shoes = ShoeStyle::Loafers;
  r.shoeCol = "#3e271c";
  return r;
}

N coffeeMug(vec3 at, const std::string& col) {
  Mat mug = surf(col, {.pattern = Pat::None, .rough = 0.28, .ink = 0.7});
  Mat coffee = surf("#3a2216", {.pattern = Pat::None, .rough = 0.2});
  Mat rim = surf("#1e1a22", {.pattern = Pat::None, .rough = 0.8});
  N g = group();
  g->add(mesh(cylinderGeo(0.055, 0.048, 0.125, 14), mug, {0, 0.0625, 0}));
  g->add(mesh(cylinderGeo(0.048, 0.048, 0.012, 12), coffee, {0, 0.118, 0}));
  g->add(mesh(torusGeo(0.036, 0.009, 8, 16, PI * 1.15), mug, {0.052, 0.065, 0}, euler(0, 0, -PI * 0.57)));
  g->add(mesh(cylinderGeo(0.058, 0.051, 0.008, 14), rim, {0, 0.004, 0}));
  g->pos = at;
  return bake(g);
}

N carvedSparrow(vec3 at, double scale, double yaw) {
  Mat wood = surf("#a86a3a", {.pattern = Pat::Planks, .w = 0.25, .h = 0.08, .rough = 0.55});
  Mat wing = surf("#844c26", {.pattern = Pat::None, .rough = 0.65});
  Mat beak = surf("#eab842", {.pattern = Pat::None, .rough = 0.45});
  N g = group();
  g->add(mesh(sphereGeo(0.075 * scale, 12, 10), wood, {0, 0.07 * scale, 0}, euler(0, 0, 0.15)));
  g->add(mesh(sphereGeo(0.048 * scale, 10, 8), wood, {0.06 * scale, 0.125 * scale, 0}));
  g->add(mesh(coneGeo(0.018 * scale, 0.045 * scale, 8), beak, {0.11 * scale, 0.125 * scale, 0}, euler(0, 0, -PI / 2)));
  g->add(box({0.09 * scale, 0.045 * scale, 0.025 * scale}, {-0.01 * scale, 0.085 * scale, 0.062 * scale}, wing, {.r = 0.01 * scale}));
  g->add(box({0.09 * scale, 0.045 * scale, 0.025 * scale}, {-0.01 * scale, 0.085 * scale, -0.062 * scale}, wing, {.r = 0.01 * scale}));
  g->pos = at;
  g->rot = euler(0, yaw, 0);
  return bake(g);
}

N paperLunchBag(vec3 at, double yaw) {
  Mat kraft = surf("#c29664", {.pattern = Pat::Paint, .rough = 0.88, .bump = 0.15, .bumpScale = 20});
  Mat fold = surf("#a2784a", {.pattern = Pat::Paint, .rough = 0.9});
  N g = group();
  g->add(slab({-0.11, 0.0, -0.07}, {0.11, 0.28, 0.07}, kraft, {.r = 0.012}));
  g->add(slab({-0.115, 0.24, -0.072}, {0.115, 0.30, 0.072}, fold, {.r = 0.01}));
  g->pos = at;
  g->rot = euler(0, yaw, 0);
  return bake(g);
}

N noteCard(vec3 at, double yaw) {
  Mat card = surf("#f8f3e4", {.pattern = Pat::Paint, .rough = 0.85});
  Mat ink = surf("#2e3c58", {.pattern = Pat::None, .rough = 0.8});
  Mat heart = surf("#d94545", {.pattern = Pat::None, .rough = 0.7});
  N g = group();
  g->add(slab({-0.13, 0.0, -0.09}, {0.13, 0.016, 0.09}, card));
  for (int i = -1; i <= 1; i++) {
    g->add(slab({-0.08, 0.016, i * 0.032 - 0.004}, {0.07, 0.020, i * 0.032 + 0.004}, ink));
  }
  g->add(mesh(sphereGeo(0.022, 8, 6), heart, {0.09, 0.020, 0.03}));
  g->pos = at;
  g->rot = euler(0, yaw, 0);
  return bake(g);
}

N medicineTote(vec3 at, double yaw) {
  Mat bag = surf("#3a5a78", {.pattern = Pat::Paint, .rough = 0.75});
  Mat crossM = surf("#f4f6fa", {.pattern = Pat::None, .rough = 0.5});
  Mat red = surf("#d84040", {.pattern = Pat::None, .rough = 0.6});
  N g = group();
  g->add(slab({-0.17, 0.0, -0.09}, {0.17, 0.25, 0.09}, bag, {.r = 0.02}));
  g->add(mesh(torusGeo(0.075, 0.015, 8, 16, PI), bag, {0, 0.25, 0}));
  g->add(slab({-0.05, 0.09, 0.088}, {0.05, 0.19, 0.095}, crossM));
  g->add(slab({-0.012, 0.11, 0.094}, {0.012, 0.17, 0.099}, red));
  g->add(slab({-0.030, 0.128, 0.094}, {0.030, 0.152, 0.099}, red));
  g->pos = at;
  g->rot = euler(0, yaw, 0);
  return bake(g);
}

}  // namespace studio::cast
