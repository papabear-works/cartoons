#include "papa_soup_war_props.h"

namespace soup_props {

N soupPot(vec3 at, bool redHot, double scale) {
  auto g = group();
  Mat potM = surf(redHot ? "#78241e" : "#2f3238", {.pattern = Pat::None, .rough = 0.42, .ink = 0.8});
  Mat rimM = surf("#525864", {.pattern = Pat::None, .rough = 0.35, .ink = 0.7});
  Mat brothM = surf(redHot ? "#ff4622" : "#e6a442", {.pattern = Pat::Paint, .rough = 0.22});

  // Base pot body resting flush at local y = 0 (height 0.28)
  g->add(mesh(cylinderGeo(0.24, 0.21, 0.28, 20), potM, {0, 0.14, 0}));
  g->add(mesh(torusGeo(0.23, 0.022, 10, 22), rimM, {0, 0.275, 0}, euler(PI / 2, 0, 0)));
  // Broth fill disc right inside the rim
  g->add(mesh(cylinderGeo(0.215, 0.215, 0.03, 18), brothM, {0, 0.258, 0}));
  // Bubbling surface highlights
  for (int i = 0; i < 4; i++) {
    double a = i * 1.65 + 0.4;
    double r = (i % 2 == 0) ? 0.08 : 0.13;
    g->add(mesh(sphereGeo(redHot ? 0.036 : 0.024, 10, 8),
                surf(redHot ? "#ffd048" : "#fff1c6", {.pattern = Pat::None, .rough = 0.2}),
                {std::cos(a) * r, 0.275, std::sin(a) * r}));
  }
  // Side loop handles
  for (double sx : {-1.0, 1.0}) {
    g->add(mesh(torusGeo(0.055, 0.016, 8, 12), rimM, {sx * 0.255, 0.19, 0}, euler(0, PI / 2, 0)));
  }

  N out = bake(g);
  out->pos = at;
  out->scl = {scale, scale, scale};
  return out;
}

N ladle(vec3 at, double yaw, double scale) {
  auto g = group();
  Mat woodM = surf("#b88248", {.pattern = Pat::Planks, .w = 0.2, .h = 0.06, .rough = 0.6});
  Mat bowlM = surf("#946234", {.pattern = Pat::None, .rough = 0.55});
  g->add(mesh(sphereGeo(0.055, 10, 8), bowlM, {0, 0.038, 0}, euler(0, 0, 0)));
  g->add(mesh(cylinderGeo(0.013, 0.016, 0.36, 8), woodM, {0.14, 0.11, 0}, euler(0, 0, -1.15)));
  g->pos = at;
  g->rot = euler(0, yaw, 0);
  g->scl = {scale, scale, scale};
  return bake(g);
}

N chiliJar(vec3 at, double scale, double tiltZ) {
  auto g = group();
  Mat glassM = surf("#d92c24", {.pattern = Pat::Paint, .rough = 0.25, .ink = 0.8});
  Mat lidM = surf("#2e2624", {.pattern = Pat::None, .rough = 0.4});
  Mat labelM = surf("#ffdd44", {.pattern = Pat::Paint, .rough = 0.6});
  Mat flameM = surf("#ff6a18", {.pattern = Pat::None, .rough = 0.3});

  // Jar height 0.24, flush at y = 0
  g->add(mesh(cylinderGeo(0.072, 0.076, 0.19, 16), glassM, {0, 0.095, 0}));
  g->add(mesh(cylinderGeo(0.064, 0.070, 0.05, 16), lidM, {0, 0.215, 0}));
  // Bold flame warning band wrapped around jar front
  g->add(mesh(cylinderGeo(0.078, 0.078, 0.075, 16), labelM, {0, 0.095, 0}));
  g->add(mesh(coneGeo(0.036, 0.065, 10), flameM, {0, 0.105, 0.070}, euler(0.2, 0, 0)));

  N out = bake(g);
  out->pos = at;
  out->rot = euler(0, 0, tiltZ);
  out->scl = {scale, scale, scale};
  return out;
}

N sugarJar(vec3 at, double scale) {
  auto g = group();
  Mat bodyM = surf("#4ea4df", {.pattern = Pat::Paint, .rough = 0.28, .ink = 0.7});
  Mat lidM = surf("#f5efe2", {.pattern = Pat::Paint, .rough = 0.5});
  Mat bandM = surf("#fffdf7", {.pattern = Pat::Paint, .rough = 0.55});

  g->add(mesh(cylinderGeo(0.070, 0.074, 0.18, 16), bodyM, {0, 0.090, 0}));
  g->add(mesh(cylinderGeo(0.062, 0.066, 0.048, 16), lidM, {0, 0.204, 0}));
  g->add(mesh(cylinderGeo(0.076, 0.076, 0.065, 16), bandM, {0, 0.090, 0}));

  N out = bake(g);
  out->pos = at;
  out->scl = {scale, scale, scale};
  return out;
}

N milkCarton(vec3 at, double yaw, double scale) {
  auto g = group();
  Mat whiteM = surf("#f6f8fc", {.pattern = Pat::Paint, .rough = 0.5, .ink = 0.8});
  Mat blueM = surf("#3580d8", {.pattern = Pat::Paint, .rough = 0.45});
  Mat capM = surf("#205ba8", {.pattern = Pat::None, .rough = 0.35});

  // Carton height ~0.27, flush at y = 0
  g->add(box({0.11, 0.21, 0.11}, {0, 0.105, 0}, whiteM, {.r = 0.008}));
  g->add(box({0.114, 0.068, 0.114}, {0, 0.115, 0}, blueM));
  g->add(slab({-0.055, 0.21, -0.055}, {0.055, 0.265, 0.055}, whiteM, {.r = 0.012}));
  g->add(mesh(cylinderGeo(0.020, 0.020, 0.026, 10), capM, {0.022, 0.272, 0.026}));

  N out = bake(g);
  out->pos = at;
  out->rot = euler(0, yaw, 0);
  out->scl = {scale, scale, scale};
  return out;
}

N steamCloud(vec3 at, bool angryRed, double scale) {
  auto g = group();
  Mat puffM = surf(angryRed ? "#ff9270" : "#f4f2ee", {.pattern = Pat::None, .rough = 0.9});
  g->add(mesh(sphereGeo(0.075, 10, 8), puffM, {0.0, 0.06, 0.0}));
  g->add(mesh(sphereGeo(0.060, 10, 8), puffM, {-0.08, 0.13, 0.02}));
  g->add(mesh(sphereGeo(0.068, 10, 8), puffM, {0.07, 0.19, -0.02}));
  g->add(mesh(sphereGeo(0.052, 10, 8), puffM, {-0.01, 0.27, 0.0}));
  N out = bake(g);
  out->pos = at;
  out->scl = {scale, scale, scale};
  return out;
}

}  // namespace soup_props
