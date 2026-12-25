#pragma once
// Recurring English drama cast presets ("PapaBear's Town") & hand-held narrative props.
#include "custom_rig.h"

namespace studio::cast {
using namespace rk;
using namespace studio::rig;

/** Elderly retired carpenter: silver hair, round glasses, warm vest, moustache & gentle eyes. */
RigSpec presetArthurRig();

/** Hardworking single mom / nurse: long wavy auburn hair, tailored cardigan/coat, pleated skirt & heels. */
RigSpec presetClaireRig();

/** Warm neighborhood elder: silver top-knot bun, cardigan, pleated skirt, slip-ons & kind eyes. */
RigSpec presetEvelynRig();

/** Kind neighborhood doctor / friend: side-swept dark hair, dress shirt, slacks, square glasses. */
RigSpec presetSamRig();

/** Hand-crafted inked narrative props (all positioned relative to world origin, scaled cleanly in metres). */
N coffeeMug(vec3 at, const std::string& col = "#f5efe4");
N carvedSparrow(vec3 at, double scale = 1.0, double yaw = 0.0);
N paperLunchBag(vec3 at, double yaw = 0.0);
N noteCard(vec3 at, double yaw = 0.0);
N medicineTote(vec3 at, double yaw = 0.0);

}  // namespace studio::cast
