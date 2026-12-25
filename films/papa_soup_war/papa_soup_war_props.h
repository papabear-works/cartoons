#pragma once
// Custom comedic kitchen props for "PapaBear's Town: Don't Touch Grandpa's Secret Soup!" (outside engine/).
#include "kit.h"

namespace soup_props {
using namespace rk;

/** Cast-iron soup pot sitting flush at `at.y`; switches visually from warm broth to glowing red-hot! */
N soupPot(vec3 at, bool redHot = false, double scale = 1.0);

/** Long wooden ladle resting on a surface or held near a pot. */
N ladle(vec3 at, double yaw = 0.25, double scale = 1.0);

/** Bright red flame-labeled spice jar ("CHILI / DEC0Y") sitting flush at `at.y`. */
N chiliJar(vec3 at, double scale = 1.0, double tiltZ = 0.0);

/** Bright blue/cream jar ("SUGAR / CINNAMON") sitting flush at `at.y`. */
N sugarJar(vec3 at, double scale = 1.0);

/** Milk carton sitting flush at `at.y`. */
N milkCarton(vec3 at, double yaw = -0.2, double scale = 1.0);

/** Soft stylized rising steam puff cluster (positions scaled relative to pot rim). */
N steamCloud(vec3 at, bool angryRed = false, double scale = 1.0);

}  // namespace soup_props
