// Implementation of the modular 2.5D character rig library (no edits to engine/).
// Matches engine/src/kit/people_*.cpp line hierarchy, unified 2-pass silhouettes,
// bounded bowArm curves, temple-wrapped hair, and clean eye/shoe/hand anatomy.
#include "custom_rig.h"
#include <algorithm>
#include <cmath>

namespace studio::rig {
namespace {

const std::string INK = "#231c20";         // warm dark ink matching engine INK ("#33262a")
const std::string EYE_DARK = "#231c20";
constexpr double FIG_UNIT = 0.0028;        // metres per figure unit
constexpr double HEAD_R = 98.0;

void inkLine(Canvas& c, vec2 a, vec2 b, const std::string& col, double w) {
  c.beginPath();
  c.moveTo(a.x, a.y);
  c.lineTo(b.x, b.y);
  c.strokeStyle(col);
  c.lineWidth(w);
  c.lineCap("round");
  c.lineJoin("round");
  c.stroke();
}

void filledCircle(Canvas& c, double x, double y, double r, const std::string& fill, const std::string& stroke = INK, double sw = 0) {
  c.beginPath();
  c.arc(x, y, r, 0, 2 * PI);
  c.fillStyle(fill);
  c.fill();
  if (sw > 0) {
    c.strokeStyle(stroke);
    c.lineWidth(sw);
    c.stroke();
  }
}

// Tapered wavy hair/fold fiber ribbon (thick at root, swells softly, tapers to a fine tip)
void drawTaperedWave(Canvas& c, vec2 a, vec2 ctrl1, vec2 ctrl2, vec2 b, double w0, double wMid, double w1, const std::string& col, int segs = 14) {
  std::vector<vec2> pts;
  pts.reserve(segs + 1);
  for (int i = 0; i <= segs; i++) {
    double u = i / double(segs), r = 1.0 - u;
    vec2 p = a * (r * r * r) + ctrl1 * (3.0 * r * r * u) + ctrl2 * (3.0 * r * u * u) + b * (u * u * u);
    pts.push_back(p);
  }
  std::vector<vec2> norm(segs + 1);
  for (int i = 0; i <= segs; i++) {
    vec2 d = pts[std::min(i + 1, segs)] - pts[std::max(i - 1, 0)];
    double l = std::max(0.5, length(d));
    norm[i] = {-d.y / l, d.x / l};
  }
  auto widthAt = [&](double u) {
    return u < 0.5 ? lerp(w0, wMid, u * 2.0) : lerp(wMid, w1, (u - 0.5) * 2.0);
  };
  c.beginPath();
  for (int i = 0; i <= segs; i++) {
    double w = widthAt(i / double(segs)) * 0.5;
    vec2 p = pts[i] + norm[i] * w;
    if (i == 0) c.moveTo(p.x, p.y);
    else c.lineTo(p.x, p.y);
  }
  for (int i = segs; i >= 0; i--) {
    double w = widthAt(i / double(segs)) * 0.5;
    vec2 p = pts[i] - norm[i] * w;
    c.lineTo(p.x, p.y);
  }
  c.closePath();
  c.fillStyle(col);
  c.fill();
}

// 3-stop directional hair gradient matching engine/src/kit/people_draw.cpp::shadeHair
void fillHairShaded(Canvas& c, double x0, double y0, double x1, double y1, const std::string& col, const std::string& hi, const std::string& dark) {
  c.fillStyle(col);
  c.fill();
  Gradient g = c.createLinearGradient(x0, y0, x1, y1);
  g.addColorStop(0.0, hi)
      .addColorStop(0.28, "rgba(255,255,255,0)")
      .addColorStop(0.58, "rgba(0,0,0,0)")
      .addColorStop(0.72, dark)
      .addColorStop(1.0, dark);
  c.globalAlpha(0.78);
  c.fillStyle(Paint(g));
  c.fill();
  c.globalAlpha(1.0);
}

// Cloth weave + subtle thread texture inside any currently-clipped garment shape
void drawClothTexture(Canvas& c, double xMin, double yMin, double xMax, double yMax,
                      const std::string& lightCol, const std::string& darkCol, int seed, int count = 75) {
  rng wr(seed);
  double W = xMax - xMin, H = yMax - yMin;
  for (int i = 0; i < count; i++) {
    double fx = xMin + wr() * W;
    double fy = yMin + wr() * H;
    double len = 2.0 + wr() * 4.5;
    double dy = (wr() - 0.5) * 1.2;
    inkLine(c, {fx, fy}, {fx + len, fy + dy}, (i % 3 == 0) ? lightCol : darkCol, 1.0 + wr() * 0.7);
  }
}

void filledEllipse(Canvas& c, double x, double y, double rx, double ry, double rot, const std::string& fill, const std::string& stroke = INK, double sw = 0) {
  c.beginPath();
  c.ellipse(x, y, rx, ry, rot, 0, 2 * PI);
  c.fillStyle(fill);
  c.fill();
  if (sw > 0) {
    c.strokeStyle(stroke);
    c.lineWidth(sw);
    c.stroke();
  }
}

// Bounded quadratic Bezier arm curve matching engine/src/kit/people_poses.cpp::bowArm
struct BowCurve {
  std::vector<vec2> pts;
  vec2 endTangent;
};

BowCurve sampleBowArm(vec2 sh, vec2 wr, double sideSign, double armLen, int segs = 16,
                      double walkDirX = 0.0, double sideWalk = 0.0) {
  vec2 a = wr - sh;
  double L = std::max(1.0, length(a));
  // Bounded natural bow: outward when facing camera, anatomically backward when walking sideways
  double bend = clamp(0.10 * L + 0.06 * std::max(0.0, armLen - L), 7.0, 17.0);
  vec2 perp{a.y / L, -a.x / L};
  double bowX = (sideWalk > 0.25 && std::fabs(walkDirX) > 0.2 && a.y > -12.0) ? -walkDirX : sideSign;
  if (perp.x * bowX < 0) perp = perp * -1.0;
  // When wrist is raised above shoulder, keep curve bowing gracefully underarm/outward
  if (a.y < -15.0 && perp.y < 0) perp = perp * -1.0;

  vec2 e = a * 0.5 + perp * bend;
  vec2 ctrl = sh + e * 2.0 - a * 0.5;
  BowCurve out;
  out.pts.reserve(segs + 1);
  for (int i = 0; i <= segs; i++) {
    double u = i / double(segs), r = 1.0 - u;
    out.pts.push_back(sh * (r * r) + ctrl * (2.0 * r * u) + wr * (u * u));
  }
  out.endTangent = wr - ctrl;
  if (length(out.endTangent) < 1e-3) out.endTangent = a;
  return out;
}

vec2 constrainArmReach(vec2 sh, vec2 wr, double reach) {
  vec2 d = wr - sh;
  double L = length(d);
  if (L < 1e-4) return wr;
  return sh + d * (reach / L);
}

// Continuous quadratic Bezier leg path (bends knees forward in walk direction when walking, straight when standing)
std::vector<vec2> sampleLegCurve(vec2 hip, vec2 ank, double sideSign, double squat, double walkPower, double strideDirX, double air, double strut, int segs = 12) {
  vec2 mid = (hip + ank) * 0.5;
  double side = std::fabs(strideDirX);
  double fwdKnee = strideDirX * (6.0 + (22.0 + 14.0 * strut) * air) * walkPower;
  double standOut = sideSign * (2.2 + 12.0 * squat) * (1.0 - walkPower * side * 0.8);
  vec2 ctrl = mid + vec2{standOut + fwdKnee, -4.0 * squat - 8.0 * air * walkPower};
  std::vector<vec2> pts;
  pts.reserve(segs + 1);
  for (int i = 0; i <= segs; i++) {
    double u = i / double(segs), r = 1.0 - u;
    pts.push_back(hip * (r * r) + ctrl * (2.0 * r * u) + ank * (u * u));
  }
  return pts;
}

// Smooth tapered ribbon along a sampled curve (2-pass unified silhouette, zero internal seams)
void drawCurvedStrip(Canvas& c, const std::vector<vec2>& pts, double w0, double w1,
                     const std::string& fill, const std::string& shade, double inkW, bool roundEnds = true) {
  const int n = (int)pts.size();
  if (n < 2) return;
  std::vector<vec2> norm(n);
  for (int i = 0; i < n; i++) {
    vec2 d = pts[std::min(i + 1, n - 1)] - pts[std::max(i - 1, 0)];
    double l = std::max(1.0, length(d));
    norm[i] = {-d.y / l, d.x / l};
  }

  auto emitRibbon = [&](double extra) {
    c.beginPath();
    c.moveTo(pts[0].x + norm[0].x * (w0 + extra), pts[0].y + norm[0].y * (w0 + extra));
    for (int i = 1; i < n; i++) {
      double w = lerp(w0, w1, i / double(n - 1)) + extra;
      c.lineTo(pts[i].x + norm[i].x * w, pts[i].y + norm[i].y * w);
    }
    for (int i = n - 1; i >= 0; i--) {
      double w = lerp(w0, w1, i / double(n - 1)) + extra;
      c.lineTo(pts[i].x - norm[i].x * w, pts[i].y - norm[i].y * w);
    }
    c.closePath();
  };

  if (inkW > 0) {
    c.save();
    c.translate(2.5, 3.5);
    if (roundEnds) {
      filledCircle(c, pts.front().x, pts.front().y, w0 + inkW * 0.52, INK);
      filledCircle(c, pts.back().x, pts.back().y, w1 + inkW * 0.52, INK);
    }
    emitRibbon(inkW * 0.52);
    c.fillStyle(INK);
    c.fill();
    c.restore();

    if (roundEnds) {
      filledCircle(c, pts.front().x, pts.front().y, w0 + inkW * 0.48, INK);
      filledCircle(c, pts.back().x, pts.back().y, w1 + inkW * 0.48, INK);
    }
    emitRibbon(inkW * 0.48);
    c.fillStyle(INK);
    c.fill();
  }

  if (roundEnds) {
    filledCircle(c, pts.front().x, pts.front().y, w0, fill);
    filledCircle(c, pts.back().x, pts.back().y, w1, fill);
  }
  emitRibbon(0.0);
  c.fillStyle(fill);
  c.fill();

  if (!shade.empty()) {
    c.beginPath();
    for (int i = 0; i < n; i++) {
      double w = lerp(w0, w1, i / double(n - 1)) * 0.25;
      vec2 p = pts[i] - norm[i] * w;
      if (i == 0) c.moveTo(p.x, p.y);
      else c.lineTo(p.x, p.y);
    }
    for (int i = n - 1; i >= 0; i--) {
      double w = lerp(w0, w1, i / double(n - 1)) * 0.92;
      vec2 p = pts[i] - norm[i] * w;
      c.lineTo(p.x, p.y);
    }
    c.closePath();
    c.fillStyle(shade);
    c.fill();
  }
}

// ================================================================== unified 2-pass hands
// Pass 0 paints the full outer INK silhouette (palm + fingers + thumb); Pass 1 fills skin cleanly inside.
void drawHand(Canvas& c, vec2 wrist, double dirAng, double sideSign, HandStyle style, HandPose pose, const std::string& skin) {
  if (style == HandStyle::InkBall) {
    filledCircle(c, wrist.x, wrist.y, 11.5, INK);
    return;
  }

  c.save();
  c.translate(wrist.x, wrist.y);
  // Keep hand orientation upright/natural for ThumbsUp; otherwise follow arm tangent
  double rot = (pose == HandPose::ThumbsUp) ? 0.0 : dirAng;
  c.rotate(rot);
  double flipY = (pose == HandPose::ThumbsUp) ? 1.0 : (std::cos(dirAng) < 0 ? -sideSign : sideSign);
  c.scale(1.0, flipY);

  const double palmR = style == HandStyle::Mitten ? 11.5 : 10.2;
  const double inkExpand = 3.2;

  for (int pass = 0; pass < 2; pass++) {
    const std::string& col = (pass == 0) ? INK : skin;
    const double pad = (pass == 0) ? inkExpand : 0.0;

    auto lobe = [&](double x0, double y0, double len, double r, double ang) {
      c.save();
      c.translate(x0, y0);
      c.rotate(ang);
      c.beginPath();
      c.roundRect(-r - pad, -r - pad, len + (r + pad) * 2.0, (r + pad) * 2.0, r + pad);
      c.fillStyle(col);
      c.fill();
      c.restore();
    };

    if (style == HandStyle::Mitten) {
      filledEllipse(c, 8.0, 0.0, palmR + 2.5 + pad, palmR - 1.0 + pad, 0, col);
      lobe(3.0, -7.5, 9.0, 4.4, -0.75);
      if (pose == HandPose::Point) lobe(13.0, -1.5, 13.0, 3.6, 0.0);
      if (pose == HandPose::ThumbsUp) lobe(3.0, -10.5, 12.0, 4.2, -1.57);
      continue;
    }

    const int count = (style == HandStyle::Cartoon5) ? 4 : 3;
    const double spreadStart = count == 4 ? -6.5 : -5.5;
    const double spreadStep = count == 4 ? 4.4 : 5.5;

    // Palm base
    filledEllipse(c, 8.0, 0.0, palmR + pad, palmR - 1.0 + pad, 0, col);

    switch (pose) {
      case HandPose::Open:
      case HandPose::Wave: {
        for (int i = 0; i < count; i++) {
          double fy = spreadStart + i * spreadStep;
          double flen = (i == 1 ? 13.0 : i == count - 1 ? 9.5 : 11.5);
          lobe(12.5, fy, flen, 3.1, (fy / 12.0) * 0.38);
        }
        lobe(5.0, -8.5, 10.5, 3.4, -0.88);
        break;
      }
      case HandPose::Point: {
        for (int i = 1; i < count; i++) lobe(10.5, spreadStart + i * spreadStep, 4.0, 3.0, 0.15);
        lobe(13.5, -4.0, 15.0, 3.2, -0.04);  // extended index along arm tangent
        lobe(6.0, -8.0, 8.0, 3.2, -0.52);
        break;
      }
      case HandPose::Peace: {
        lobe(13.5, -4.8, 14.5, 3.1, -0.22);
        lobe(13.5, 1.2, 14.0, 3.1, 0.20);
        for (int i = 2; i < count; i++) lobe(10.0, spreadStart + i * spreadStep, 3.8, 3.0, 0.25);
        lobe(5.5, -7.5, 8.0, 3.2, -0.42);
        break;
      }
      case HandPose::ThumbsUp: {
        // Upright fist + strong upward thumb
        filledEllipse(c, 4.0, 2.0, 11.0 + pad, 9.5 + pad, 0, col);
        lobe(2.0, -9.0, 14.5, 3.6, -1.57);
        break;
      }
      case HandPose::Fist:
      case HandPose::Grip: {
        filledEllipse(c, 10.5, 0.5, 10.5 + pad, 9.0 + pad, 0, col);
        lobe(5.5, -7.0, 8.5, 3.2, -0.28);
        break;
      }
      case HandPose::Relaxed:
      default: {
        for (int i = 0; i < count; i++) {
          double fy = spreadStart + i * spreadStep;
          lobe(12.0, fy, 8.5 + (i == 1 ? 1.8 : 0.0), 3.0, 0.14 + i * 0.06);
        }
        lobe(5.0, -8.0, 8.5, 3.3, -0.62);
        break;
      }
    }
  }

  // Thin interior knuckle/palm creases only (1.5 px, never thick borders)
  if (style != HandStyle::Mitten) {
    if (pose == HandPose::Fist || pose == HandPose::Grip || pose == HandPose::ThumbsUp) {
      for (int i = -1; i <= 1; i++) inkLine(c, {7.5, i * 4.2}, {13.5, i * 4.2}, "rgba(110,72,62,0.55)", 1.5);
    } else {
      inkLine(c, {6.5, -1.5}, {10.5, 3.5}, "rgba(110,72,62,0.45)", 1.5);
    }
  }
  c.restore();
}

// ================================================================== walk & action kinematics helpers
constexpr double LEAD = 2.0 / 30.0;  // pupils lead the head by 2 frames

double reachWithSettle(const RigKey& k, double t, double speed, double bounce) {
  double d = k.dur * speed;
  double late = t - k.t - d;
  if (d <= 0) return t < k.t ? 0.0 : 1.0;
  if (late < 0) return ease(clamp((t - k.t) / d), k.ease);
  return late < 0.6 ? 1.0 + k.settle * bounce * std::exp(-8.0 * late) * std::sin(20.0 * late) : 1.0;
}

double popAt(double u) {
  if (u <= 0) return 0.0;
  if (u < 0.067) return ease(u / 0.067, "out");
  return 1.0 + 1.25 * std::exp(-11.0 * (u - 0.067)) * std::sin(18.0 * (u - 0.067));
}

double blinkAt(double u) {
  if (u < -1e-6 || u > 0.0999) return 0.0;
  return u < 0.0666 ? 1.0 : 0.5;
}

// Double-support hip bounce: drops when legs spread wide, rises smoothly over planted passing leg
double hipBob(double phaseRad, double walkPower, double strut) {
  double high = std::cos(phaseRad * 2.0 - 0.27 * 4.0 * PI);
  double beat = std::abs(std::sin(phaseRad * 2.0));
  return ((8.0 - 7.0 * high) - 5.0 * beat * strut) * walkPower;
}

struct PosePreset {
  vec2 handL, handR;
  HandPose poseL = HandPose::Relaxed, poseR = HandPose::Relaxed;
  double lean = 0.0, tilt = 0.0, squat = 0.0;
};

PosePreset poseTargets(const std::string& name, const RigSpec& s) {
  const double sh = s.shoulderW;
  const double bh = s.torsoH;
  const double hs = s.headScale;
  PosePreset p;
  p.handL = {-sh - 16.0, bh - 12.0};
  p.handR = {sh + 16.0, bh - 12.0};

  if (name == "hipsHands") {
    p.handL = {-s.hipW - 10.0, bh - 18.0};
    p.handR = {s.hipW + 10.0, bh - 18.0};
    p.poseL = p.poseR = HandPose::Fist;
  } else if (name == "handOnHip") {
    p.handR = {s.hipW + 10.0, bh - 18.0};
    p.poseR = HandPose::Fist;
  } else if (name == "armsUp") {
    p.handL = {-sh - 96.0 * hs, -78.0 * hs};
    p.handR = {sh + 96.0 * hs, -78.0 * hs};
    p.poseL = p.poseR = HandPose::Open;
    p.tilt = -3.0;
  } else if (name == "wave") {
    p.handR = {sh + 104.0 * hs, -44.0 * hs};
    p.poseR = HandPose::Wave;
  } else if (name == "point") {
    p.handR = {sh + 68.0, 12.0};
    p.poseR = HandPose::Point;
    p.lean = 2.0;
  } else if (name == "shrug") {
    p.handL = {-sh - 34.0, 26.0};
    p.handR = {sh + 34.0, 26.0};
    p.poseL = p.poseR = HandPose::Open;
    p.tilt = -2.0;
  } else if (name == "slump") {
    p.handL = {-20.0, bh + 12.0};
    p.handR = {20.0, bh + 12.0};
    p.lean = 6.0;
    p.tilt = 8.0;
    p.squat = 0.08;
  } else if (name == "think") {
    p.handL = {-28.0, bh - 8.0};
    p.handR = {18.0, 8.0};
    p.poseR = HandPose::Fist;
    p.tilt = 6.0;
  } else if (name == "strut") {
    p.handL = {-sh - 24.0, bh - 26.0};
    p.handR = {sh + 24.0, bh - 26.0};
    p.lean = -3.0;
  }
  return p;
}

// ================================================================== feet / shoes (2-pass silhouette, flush sole at y = +22)
void drawShoe(Canvas& c, vec2 ankle, double facingSign, ShoeStyle style,
              const std::string& shoeCol, const std::string& soleCol, const std::string& skin, const std::string& sockCol, double tiltRad = 0.0) {
  c.save();
  c.translate(ankle.x, ankle.y);
  c.rotate(tiltRad);
  c.scale(facingSign, 1.0);

  // Sock cuff sits above ankle inside shoe top (never pokes below sole!)
  if (style == ShoeStyle::Sneakers || style == ShoeStyle::Loafers || style == ShoeStyle::SlipOns) {
    c.beginPath();
    c.roundRect(-10, -16, 20, 16, 4);
    c.fillStyle(INK);
    c.fill();
    c.beginPath();
    c.roundRect(-7, -13, 14, 12, 3);
    c.fillStyle(sockCol);
    c.fill();
  }

  if (style == ShoeStyle::Barefoot) {
    for (int pass = 0; pass < 2; pass++) {
      double p = pass == 0 ? 3.5 : 0.0;
      c.beginPath();
      c.roundRect(-13 - p, -3 - p, 44 + p * 2, 21 + p * 2, 9 + p);
      c.fillStyle(pass == 0 ? INK : skin);
      c.fill();
    }
    for (int i = 0; i < 3; i++) inkLine(c, {20 + i * 4.5, 7}, {20 + i * 4.5, 14}, "rgba(110,72,62,0.5)", 1.5);
    c.restore();
    return;
  }

  if (style == ShoeStyle::Sandals) {
    for (int pass = 0; pass < 2; pass++) {
      double p = pass == 0 ? 3.5 : 0.0;
      c.beginPath();
      c.roundRect(-13 - p, -2 - p, 44 + p * 2, 18 + p * 2, 8 + p);
      c.fillStyle(pass == 0 ? INK : skin);
      c.fill();
    }
    c.beginPath();
    c.roundRect(-15, 12, 50, 9, 3.5);
    c.fillStyle(INK);
    c.fill();
    c.beginPath();
    c.roundRect(-12, 13.5, 44, 5.5, 2.5);
    c.fillStyle(soleCol);
    c.fill();
    inkLine(c, {-3, 0}, {-1, 13.5}, shoeCol, 5.5);
    inkLine(c, {15, 1}, {18, 13.5}, shoeCol, 5.5);
    c.restore();
    return;
  }

  if (style == ShoeStyle::Booties) {
    // Soft rounded baby booties with folded knit cuff
    for (int pass = 0; pass < 2; pass++) {
      double p = pass == 0 ? 3.5 : 0.0;
      c.beginPath();
      c.roundRect(-14 - p, -8 - p, 44 + p * 2, 24 + p * 2, 12 + p);
      c.fillStyle(pass == 0 ? INK : shoeCol);
      c.fill();
    }
    c.beginPath();
    c.roundRect(-12, -13, 24, 9, 4);
    c.fillStyle(soleCol);
    c.fill();
    c.strokeStyle(INK);
    c.lineWidth(2.4);
    c.stroke();
    c.restore();
    return;
  }

  if (style == ShoeStyle::Boots) {
    for (int pass = 0; pass < 2; pass++) {
      double p = pass == 0 ? 3.8 : 0.0;
      c.beginPath();
      c.roundRect(-16 - p, -24 - p, 30 + p * 2, 38 + p * 2, 6 + p);
      c.fillStyle(pass == 0 ? INK : shoeCol);
      c.fill();
      c.beginPath();
      c.roundRect(-17 - p, -3 - p, 54 + p * 2, 22 + p * 2, 9 + p);
      c.fillStyle(pass == 0 ? INK : shoeCol);
      c.fill();
    }
    c.beginPath();
    c.roundRect(-16, 13, 52, 9, 3.5);
    c.fillStyle(INK);
    c.fill();
    c.beginPath();
    c.roundRect(-13, 14.5, 46, 5.5, 2.5);
    c.fillStyle(soleCol);
    c.fill();
    for (int i = 0; i < 3; i++) inkLine(c, {3.0, -14.0 + i * 6.5}, {12.0, -14.0 + i * 6.5}, soleCol, 2.2);
    c.restore();
    return;
  }

  if (style == ShoeStyle::HighTops) {
    for (int pass = 0; pass < 2; pass++) {
      double p = pass == 0 ? 3.8 : 0.0;
      c.beginPath();
      c.roundRect(-16 - p, -20 - p, 28 + p * 2, 34 + p * 2, 7 + p);
      c.fillStyle(pass == 0 ? INK : shoeCol);
      c.fill();
      c.beginPath();
      c.roundRect(-16 - p, -4 - p, 54 + p * 2, 22 + p * 2, 10 + p);
      c.fillStyle(pass == 0 ? INK : shoeCol);
      c.fill();
    }
    c.beginPath();
    c.roundRect(-15, -21, 26, 7, 3);
    c.fillStyle(soleCol);
    c.fill();
    c.beginPath();
    c.roundRect(-16, 12, 54, 9, 3.5);
    c.fillStyle(INK);
    c.fill();
    c.beginPath();
    c.roundRect(-13, 13.5, 48, 5.5, 2.5);
    c.fillStyle(soleCol);
    c.fill();
    filledEllipse(c, 28, 10, 8, 5.5, 0, soleCol);
    for (int i = 0; i < 3; i++) inkLine(c, {2.0, -10.0 + i * 6.0}, {12.0, -8.0 + i * 6.0}, soleCol, 2.2);
    c.restore();
    return;
  }

  if (style == ShoeStyle::Heels) {
    for (int pass = 0; pass < 2; pass++) {
      double p = pass == 0 ? 3.5 : 0.0;
      c.beginPath();
      c.roundRect(-13 - p, -3 - p, 44 + p * 2, 16 + p * 2, 8 + p);
      c.fillStyle(pass == 0 ? INK : skin);
      c.fill();
      c.beginPath();
      c.moveTo(-15 - p, 4 - p);
      c.lineTo(36 + p, 8 - p);
      c.quadraticCurveTo(40 + p, 19 + p, 24, 20 + p);
      c.lineTo(-4, 17 + p);
      c.lineTo(-7, 21 + p);
      c.lineTo(-15 - p, 21 + p);
      c.closePath();
      c.fillStyle(pass == 0 ? INK : shoeCol);
      c.fill();
    }
    inkLine(c, {-4, 4}, {8, 8}, shoeCol, 3.2);
    c.restore();
    return;
  }

  if (style == ShoeStyle::SlipOns) {
    for (int pass = 0; pass < 2; pass++) {
      double p = pass == 0 ? 3.5 : 0.0;
      c.beginPath();
      c.roundRect(-16 - p, -4 - p, 52 + p * 2, 22 + p * 2, 10 + p);
      c.fillStyle(pass == 0 ? INK : shoeCol);
      c.fill();
    }
    c.beginPath();
    c.roundRect(-15, 11, 50, 10, 4);
    c.fillStyle(INK);
    c.fill();
    c.beginPath();
    c.roundRect(-12, 12.5, 44, 6, 3);
    c.fillStyle(soleCol);
    c.fill();
    c.beginPath();
    c.roundRect(1, -2, 13, 9, 4);
    c.fillStyle(soleCol);
    c.fill();
    c.restore();
    return;
  }

  if (style == ShoeStyle::Loafers) {
    for (int pass = 0; pass < 2; pass++) {
      double p = pass == 0 ? 3.5 : 0.0;
      c.beginPath();
      c.roundRect(-16 - p, -3 - p, 52 + p * 2, 21 + p * 2, 9 + p);
      c.fillStyle(pass == 0 ? INK : shoeCol);
      c.fill();
    }
    c.beginPath();
    c.roundRect(-14, 13, 48, 7, 3);
    c.fillStyle(soleCol);
    c.fill();
    inkLine(c, {7, 2}, {20, 2}, INK, 3.2);
    c.restore();
    return;
  }

  // Sneakers: unified 2-pass silhouette, flat white sole flush at y = +21 (no black circles below!)
  for (int pass = 0; pass < 2; pass++) {
    double p = pass == 0 ? 3.6 : 0.0;
    c.beginPath();
    c.roundRect(-16 - p, -6 - p, 54 + p * 2, 24 + p * 2, 10 + p);
    c.fillStyle(pass == 0 ? INK : shoeCol);
    c.fill();
  }
  c.beginPath();
  c.roundRect(-16, 12, 54, 9, 3.5);
  c.fillStyle(INK);
  c.fill();
  c.beginPath();
  c.roundRect(-13, 13.5, 48, 5.5, 2.5);
  c.fillStyle(soleCol);
  c.fill();
  filledEllipse(c, 28, 10, 8, 5.5, 0, soleCol);
  inkLine(c, {4, 11}, {15, 2}, soleCol, 3.4);
  inkLine(c, {8, -1}, {16, 2.5}, soleCol, 2.0);
  inkLine(c, {12, 1.5}, {20, 5}, soleCol, 2.0);
  c.restore();
}

// ================================================================== torso & rounded bean silhouette (4-level ink hierarchy)
void drawTorsoAndShoulders(Canvas& c, const RigSpec& s, double neckY, double hipY, double yaw) {
  const double shW = s.shoulderW;
  const double wW = s.waistW;
  const double hW = s.hipW;
  const double H = hipY - neckY;
  const double shift = clamp(yaw, -1, 1) * 32.0;

  double capLift = s.shoulder == ShoulderStyle::Padded ? -10.0 : s.shoulder == ShoulderStyle::Square ? -4.0 : s.shoulder == ShoulderStyle::Sloped ? 9.0 : 2.0;
  double capOut = s.shoulder == ShoulderStyle::Padded ? 10.0 : s.shoulder == ShoulderStyle::Square ? 6.0 : 0.0;

  // Rounded bean/bell silhouette matching engine/src/kit/people_draw.cpp::bodyPath
  auto torsoPath = [&]() {
    c.beginPath();
    c.moveTo(-shW * 0.55, neckY - 8);
    c.quadraticCurveTo(0, neckY - 12, shW * 0.55, neckY - 8);
    c.quadraticCurveTo(shW + capOut, neckY + 6 + capLift, shW + capOut * 0.5, neckY + H * 0.16);
    c.bezierCurveTo(wW + 4, neckY + H * 0.48, hW + 4, neckY + H * 0.80, hW * 0.88, hipY + 8);
    c.quadraticCurveTo(0, hipY + 24, -hW * 0.88, hipY + 8);
    c.bezierCurveTo(-hW - 4, neckY + H * 0.80, -wW - 4, neckY + H * 0.48, -shW - capOut * 0.5, neckY + H * 0.16);
    c.quadraticCurveTo(-shW - capOut, neckY + 6 + capLift, -shW * 0.55, neckY - 8);
    c.closePath();
  };

  // Level 1: Thick cut-out ink silhouette dragged toward shade side
  c.save();
  c.translate(4.5, 5.5);
  torsoPath();
  c.fillStyle(INK);
  c.fill();
  c.restore();

  torsoPath();
  c.strokeStyle(INK);
  c.lineWidth(9.5);
  c.lineJoin("round");
  c.stroke();
  c.fillStyle(s.topCol);
  c.fill();

  c.save();
  torsoPath();
  c.clip();

  // Soft shade band + subtle chin shadow under neck + lit left edge satin sheen
  Gradient g = c.createLinearGradient(-hW, 0, hW + 10, 0);
  g.addColorStop(0.0, "rgba(255,248,230,0.22)")
      .addColorStop(0.35, "rgba(255,248,230,0.04)")
      .addColorStop(0.62, "rgba(38,52,96,0.16)")
      .addColorStop(0.80, "rgba(32,44,86,0.34)")
      .addColorStop(1.0, "rgba(24,34,68,0.52)");
  c.fillStyle(Paint(g));
  c.fillRect(-hW - 30, neckY - 30, (hW + 30) * 2, H + 80);

  double chinFade = s.upper == UpperStyle::Vest ? 0.16 : 0.24;
  Gradient chin = c.createRadialGradient(shift, neckY - 8, 6.0, shift, neckY + 4, shW * 0.65);
  chin.addColorStop(0.0, "rgba(38,48,88," + std::to_string(chinFade) + ")").addColorStop(1.0, "rgba(38,48,88,0)");
  c.fillStyle(Paint(chin));
  c.fillRect(-hW - 20, neckY - 14, (hW + 20) * 2, H * 0.28);

  // Rich fabric weave flecks (matching people_cast.cpp::weave)
  drawClothTexture(c, -hW, neckY, hW, hipY + 12, "rgba(255,255,255,0.18)", "rgba(12,24,36,0.22)", 17, 90);

  // Lower ribbing / hem band with knit vertical lines
  if (s.upper == UpperStyle::Jacket || s.upper == UpperStyle::Hoodie || s.upper == UpperStyle::Cardigan) {
    c.fillStyle(s.topShade);
    c.fillRect(-hW - 20, hipY - 10, (hW + 20) * 2, 38);
    for (int i = -12; i <= 12; i++) {
      double rx = i * 7.5 + shift * 0.5;
      inkLine(c, {rx, hipY - 7}, {rx * 0.98, hipY + 20}, "rgba(12,20,30,0.42)", 1.5);
    }
    inkLine(c, {-hW, hipY - 10}, {hW, hipY - 10}, "rgba(16,22,32,0.60)", 2.4);
    inkLine(c, {-hW, hipY - 7}, {hW, hipY - 7}, "rgba(255,255,255,0.14)", 1.2);
  }

  // Waist & elbow crease folds (tapered cloth wrinkles)
  drawTaperedWave(c, {-wW + 4, neckY + H * 0.52}, {-wW + 18, neckY + H * 0.56}, {-wW + 24, neckY + H * 0.55}, {-wW + 34, neckY + H * 0.53}, 2.0, 3.8, 0.5, "rgba(12,24,36,0.28)", 10);
  drawTaperedWave(c, {wW - 4, neckY + H * 0.54}, {wW - 18, neckY + H * 0.58}, {wW - 24, neckY + H * 0.57}, {wW - 34, neckY + H * 0.55}, 2.0, 3.8, 0.5, "rgba(12,24,36,0.28)", 10);
  drawTaperedWave(c, {shift - 8, hipY - 12}, {shift - 13, hipY - 22}, {shift - 11, hipY - 30}, {shift - 9, hipY - 38}, 1.5, 3.0, 0.5, "rgba(12,24,36,0.26)", 10);
  drawTaperedWave(c, {shift + 9, hipY - 12}, {shift + 14, hipY - 20}, {shift + 12, hipY - 27}, {shift + 10, hipY - 33}, 1.5, 3.0, 0.5, "rgba(12,24,36,0.26)", 10);

  // Level 2 & 3: Outfit details with thin/medium ink hierarchy
  switch (s.upper) {
    case UpperStyle::Jacket: {
      // Open tee triangle + sculpted collar flaps + dashed zip + orange pull + pockets
      c.beginPath();
      c.moveTo(shift - 22, neckY - 14);
      c.lineTo(shift + 22, neckY - 14);
      c.lineTo(shift, neckY + 52);
      c.closePath();
      c.fillStyle(s.topAccent);
      c.fill();
      c.strokeStyle(INK);
      c.lineWidth(2.4);
      c.stroke();
      inkLine(c, {shift - 16, neckY + 4}, {shift, neckY + 18}, "#cdbf9f", 2.0);
      inkLine(c, {shift, neckY + 18}, {shift + 16, neckY + 4}, "#cdbf9f", 2.0);

      // Collar flaps with highlight stitch
      for (double sx : {-1.0, 1.0}) {
        c.beginPath();
        c.moveTo(shift + sx * 22, neckY - 14);
        c.lineTo(shift + sx * 36, neckY + 12);
        c.lineTo(shift + sx * 22, neckY + 40);
        c.lineTo(shift + sx * 3, neckY + 52);
        c.closePath();
        c.fillStyle(s.topCol);
        c.fill();
        c.strokeStyle(INK);
        c.lineWidth(2.6);
        c.stroke();
        inkLine(c, {shift + sx * 29, neckY + 2}, {shift + sx * 21, neckY + 34}, "rgba(255,255,255,0.28)", 1.5);
      }
      // Raglan seams (thin)
      inkLine(c, {shift - 26, neckY + 6}, {-shW + 2, neckY + 60}, "rgba(12,48,52,0.72)", 2.0);
      inkLine(c, {shift + 26, neckY + 6}, {shW - 2, neckY + 60}, "rgba(12,48,52,0.72)", 2.0);
      // Slanted hip pockets with highlight stitch
      for (double sx : {-1.0, 1.0}) {
        double px = shift * 0.8 + sx * 30;
        inkLine(c, {px - sx * 5, hipY - 42}, {px + sx * 6, hipY - 16}, s.topShade, 3.8);
        inkLine(c, {px - sx * 7, hipY - 40}, {px + sx * 4, hipY - 16}, "rgba(255,255,255,0.32)", 1.3);
      }
      // Zipper + orange pull
      inkLine(c, {shift, neckY + 52}, {shift, hipY + 22}, s.topShade, 4.0);
      c.setLineDash({2.5, 2.5});
      inkLine(c, {shift, neckY + 54}, {shift, hipY + 22}, "#dfe4e6", 2.0);
      c.setLineDash({});
      inkLine(c, {shift - 1, neckY + 58}, {shift - 1, neckY + 70}, s.trimCol, 3.2);
      // Chest zip pocket + orange pull
      inkLine(c, {shift + 17, neckY + 65}, {shift + 38, neckY + 60}, s.topShade, 4.0);
      inkLine(c, {shift + 19, neckY + 64}, {shift + 36, neckY + 60}, "#d7dde0", 1.3);
      inkLine(c, {shift + 37, neckY + 61}, {shift + 38, neckY + 70}, s.trimCol, 2.8);
      break;
    }
    case UpperStyle::Hoodie: {
      c.beginPath();
      c.roundRect(shift - 32, hipY - 54, 64, 34, 8);
      c.fillStyle(s.topShade);
      c.fill();
      c.strokeStyle(INK);
      c.lineWidth(2.2);
      c.stroke();
      inkLine(c, {shift - 10, neckY + 6}, {shift - 12, neckY + 48}, s.topAccent, 3.4);
      inkLine(c, {shift + 10, neckY + 6}, {shift + 12, neckY + 48}, s.topAccent, 3.4);
      break;
    }
    case UpperStyle::Striped: {
      for (double y = neckY + 28; y < hipY + 6; y += 24) {
        c.fillStyle(s.topShade);
        c.fillRect(-hW - 20, y, (hW + 20) * 2, 10);
      }
      break;
    }
    case UpperStyle::Coat: {
      inkLine(c, {shift + 6, neckY + 20}, {shift + 8, hipY + 24}, s.topShade, 2.8);
      for (int i = 0; i < 3; i++) {
        filledCircle(c, shift - 12, neckY + 60 + i * 30, 4.0, s.trimCol, INK, 1.8);
        filledCircle(c, shift + 16, neckY + 60 + i * 30, 4.0, s.trimCol, INK, 1.8);
      }
      break;
    }
    case UpperStyle::Polo: {
      c.beginPath();
      c.roundRect(shift - 9, neckY + 2, 18, 42, 4);
      c.fillStyle(s.topAccent);
      c.fill();
      filledCircle(c, shift, neckY + 18, 2.8, INK);
      filledCircle(c, shift, neckY + 32, 2.8, INK);
      break;
    }
    case UpperStyle::Cardigan: {
      c.beginPath();
      c.moveTo(shift - 22, neckY - 10);
      c.lineTo(shift + 22, neckY - 10);
      c.lineTo(shift, neckY + 78);
      c.closePath();
      c.fillStyle(s.topAccent);
      c.fill();
      c.strokeStyle(INK);
      c.lineWidth(2.2);
      c.stroke();
      for (int i = 0; i < 3; i++) filledCircle(c, shift, neckY + 94 + i * 22, 4.0, s.trimCol, INK, 1.8);
      break;
    }
    case UpperStyle::Overalls: {
      // Denim/canvas bib overalls over shirt
      c.fillStyle(s.topAccent);
      c.fillRect(-hW - 10, neckY - 12, (hW + 10) * 2, H * 0.44);
      c.fillStyle(s.topCol);
      c.fillRect(-wW * 0.72, neckY + H * 0.28, wW * 1.44, H * 0.78);
      c.strokeStyle(INK);
      c.lineWidth(2.6);
      c.strokeRect(-wW * 0.72, neckY + H * 0.28, wW * 1.44, H * 0.78);
      // Shoulder straps + brass buttons
      for (double sx : {-1.0, 1.0}) {
        inkLine(c, {sx * shW * 0.48, neckY - 6}, {sx * wW * 0.52, neckY + H * 0.30}, s.topCol, 13.0);
        inkLine(c, {sx * shW * 0.48, neckY - 6}, {sx * wW * 0.52, neckY + H * 0.30}, INK, 2.2);
        filledCircle(c, sx * wW * 0.52, neckY + H * 0.32, 4.4, "#f2c144", INK, 1.8);
      }
      // Bib center pocket
      c.beginPath();
      c.roundRect(shift - 18, neckY + H * 0.44, 36, 26, 4);
      c.fillStyle(s.topShade);
      c.fill();
      c.strokeStyle(INK);
      c.lineWidth(2.0);
      c.stroke();
      break;
    }
    case UpperStyle::Onesie: {
      // Soft baby romper with Peter Pan collar + snap trim
      for (double sx : {-1.0, 1.0}) {
        filledEllipse(c, shift + sx * 16, neckY + 8, 16, 10, sx * 0.25, s.topAccent, INK, 2.2);
      }
      c.beginPath();
      c.roundRect(shift - 22, neckY + 34, 44, 28, 8);
      c.fillStyle(s.topAccent);
      c.fill();
      c.strokeStyle(INK);
      c.lineWidth(2.0);
      c.stroke();
      for (int i = -1; i <= 1; i++) filledCircle(c, shift + i * 16.0, hipY + 8, 3.0, s.trimCol, INK, 1.4);
      break;
    }
    case UpperStyle::Suit: {
      // Crisp white V-shirt + necktie + notched lapels + pocket square + buttons
      c.beginPath();
      c.moveTo(shift - 22, neckY - 12);
      c.lineTo(shift + 22, neckY - 12);
      c.lineTo(shift, neckY + 72);
      c.closePath();
      c.fillStyle(s.topAccent);
      c.fill();
      c.strokeStyle(INK);
      c.lineWidth(2.4);
      c.stroke();
      // Necktie
      c.beginPath();
      c.moveTo(shift - 6, neckY - 8);
      c.lineTo(shift + 6, neckY - 8);
      c.lineTo(shift + 8, neckY + 42);
      c.lineTo(shift, neckY + 58);
      c.lineTo(shift - 8, neckY + 42);
      c.closePath();
      c.fillStyle(s.trimCol);
      c.fill();
      c.strokeStyle(INK);
      c.lineWidth(2.0);
      c.stroke();
      // Notched lapels
      for (double sx : {-1.0, 1.0}) {
        c.beginPath();
        c.moveTo(shift + sx * 22, neckY - 12);
        c.lineTo(shift + sx * 38, neckY + 18);
        c.lineTo(shift + sx * 22, neckY + 38);
        c.lineTo(shift + sx * 2, neckY + 72);
        c.closePath();
        c.fillStyle(s.topShade);
        c.fill();
        c.strokeStyle(INK);
        c.lineWidth(2.4);
        c.stroke();
      }
      inkLine(c, {shift, neckY + 72}, {shift, hipY + 22}, INK, 2.8);
      for (int i = 0; i < 2; i++) filledCircle(c, shift + 8, neckY + 96 + i * 28, 4.0, s.trimCol, INK, 1.8);
      // Chest pocket square
      c.beginPath();
      c.moveTo(shift + 18, neckY + 46);
      c.lineTo(shift + 28, neckY + 36);
      c.lineTo(shift + 38, neckY + 46);
      c.closePath();
      c.fillStyle(s.topAccent);
      c.fill();
      inkLine(c, {shift + 16, neckY + 46}, {shift + 40, neckY + 46}, INK, 2.6);
      break;
    }
    case UpperStyle::Vest: {
      // Pointed shirt collar + crisp V-bib + tailored waistcoat + buttons + welt pockets
      c.beginPath();
      c.moveTo(shift - 22, neckY - 12);
      c.lineTo(shift + 22, neckY - 12);
      c.lineTo(shift, neckY + 56);
      c.closePath();
      c.fillStyle(s.topAccent);
      c.fill();
      c.strokeStyle(INK);
      c.lineWidth(2.4);
      c.stroke();
      for (double sx : {-1.0, 1.0}) {
        c.beginPath();
        c.moveTo(shift, neckY + 4);
        c.lineTo(shift + sx * 22, neckY - 12);
        c.lineTo(shift + sx * 26, neckY + 14);
        c.closePath();
        c.fillStyle(s.topAccent);
        c.fill();
        c.strokeStyle(INK);
        c.lineWidth(2.2);
        c.stroke();
      }
      inkLine(c, {shift, neckY + 56}, {shift, hipY + 22}, INK, 2.6);
      for (int i = 0; i < 3; i++) filledCircle(c, shift, neckY + 76 + i * 24, 3.8, s.trimCol, INK, 1.8);
      for (double sx : {-1.0, 1.0}) {
        inkLine(c, {shift + sx * 18, hipY - 36}, {shift + sx * 38, hipY - 36}, s.topShade, 3.8);
      }
      break;
    }
    case UpperStyle::DressShirt: {
      // Pointed collar flaps + vertical button placket + pocket
      for (double sx : {-1.0, 1.0}) {
        c.beginPath();
        c.moveTo(shift, neckY + 14);
        c.lineTo(shift + sx * 24, neckY - 10);
        c.lineTo(shift + sx * 28, neckY + 18);
        c.closePath();
        c.fillStyle(s.topAccent);
        c.fill();
        c.strokeStyle(INK);
        c.lineWidth(2.4);
        c.stroke();
      }
      inkLine(c, {shift, neckY + 14}, {shift, hipY + 22}, s.topShade, 3.0);
      for (int i = 0; i < 4; i++) filledCircle(c, shift, neckY + 34 + i * 30, 3.2, s.trimCol, INK, 1.6);
      c.beginPath();
      c.roundRect(shift + 16, neckY + 46, 22, 24, 4);
      c.fillStyle(s.topShade);
      c.fill();
      c.strokeStyle(INK);
      c.lineWidth(2.0);
      c.stroke();
      break;
    }
    case UpperStyle::Tank: {
      // Deep scoop collarbone cutout showing skin + athletic trim
      c.beginPath();
      c.moveTo(shift - 26, neckY - 14);
      c.quadraticCurveTo(shift, neckY + 42, shift + 26, neckY - 14);
      c.closePath();
      c.fillStyle(s.skin);
      c.fill();
      c.strokeStyle(s.trimCol);
      c.lineWidth(5.5);
      c.stroke();
      c.strokeStyle(INK);
      c.lineWidth(2.6);
      c.stroke();
      inkLine(c, {-wW * 0.45, neckY + H * 0.44}, {wW * 0.45, neckY + H * 0.44}, s.trimCol, 4.5);
      break;
    }
    case UpperStyle::Tee:
    default: {
      c.beginPath();
      c.arc(shift, neckY + 2, 24, 0.15, PI - 0.15);
      c.strokeStyle(s.topAccent);
      c.lineWidth(5.5);
      c.stroke();
      break;
    }
  }

  // Trouser belt + buckle when wearing tucked tops with Pants/Jeans/Cargo/Shorts
  bool tuckedTop = (s.upper == UpperStyle::Tee || s.upper == UpperStyle::Polo ||
                    s.upper == UpperStyle::DressShirt || s.upper == UpperStyle::Vest ||
                    s.upper == UpperStyle::Tank || s.upper == UpperStyle::Striped ||
                    s.upper == UpperStyle::Cardigan);
  bool beltedBottom = (s.lower == LowerStyle::Pants || s.lower == LowerStyle::Jeans ||
                       s.lower == LowerStyle::Cargo || s.lower == LowerStyle::Shorts);
  if (tuckedTop && beltedBottom) {
    c.fillStyle(s.beltCol);
    c.fillRect(-hW - 10, hipY - 4, (hW + 10) * 2, 16);
    inkLine(c, {-hW - 10, hipY - 4}, {hW + 10, hipY - 4}, INK, 2.4);
    inkLine(c, {-hW - 10, hipY + 12}, {hW + 10, hipY + 12}, INK, 2.4);
    c.beginPath();
    c.roundRect(shift - 12, hipY - 6, 24, 20, 4);
    c.fillStyle("#e5b654");
    c.fill();
    c.strokeStyle(INK);
    c.lineWidth(2.4);
    c.stroke();
    c.beginPath();
    c.roundRect(shift - 6, hipY - 1, 12, 10, 2);
    c.fillStyle(s.beltCol);
    c.fill();
  }
  c.restore();

  if (s.shoulder == ShoulderStyle::Padded) {
    for (double sx : {-1.0, 1.0}) {
      filledEllipse(c, sx * (shW - 2), neckY + 14, 15, 10, sx * 0.25, s.topShade, INK, 2.6);
    }
  }
}

// ================================================================== D-shape mouth & deterministic lipsync
struct MouthParams {
  bool closed = false;
  double w = 21.0;          // half-width at mouth corners
  double cornerY = -4.0;    // vertical corner offset (negative = lifted smile corners)
  double topBow = 1.5;      // upper lip center curve offset (+ dips gently downward, - arches up)
  double botY = 18.0;       // lower bowl depth below center
  double roundO = 0.0;      // 0 = crisp D-shape, 1 = rounded O-vowel oval
  double teethTop = 0.34;   // fraction of upper bowl showing sculpted teeth
  double teethBot = 0.0;    // fraction of lower bowl showing lower teeth (grin / gritted)
  double tongue = 0.55;     // 0..1 warm tongue mound height
  int toothDivs = 0;        // >0 adds vertical tooth lines (grin / gritted)
  bool cornerTicks = true;  // subtle smiling corner accents
};

MouthParams lerpMouth(const MouthParams& a, const MouthParams& b, double k) {
  MouthParams m;
  m.closed = b.closed;
  m.w = lerp(a.w, b.w, k);
  m.cornerY = lerp(a.cornerY, b.cornerY, k);
  m.topBow = lerp(a.topBow, b.topBow, k);
  m.botY = lerp(a.botY, b.botY, k);
  m.roundO = lerp(a.roundO, b.roundO, k);
  m.teethTop = lerp(a.teethTop, b.teethTop, k);
  m.teethBot = lerp(a.teethBot, b.teethBot, k);
  m.tongue = lerp(a.tongue, b.tongue, k);
  m.toothDivs = (k < 0.5) ? a.toothDivs : b.toothDivs;
  m.cornerTicks = (k < 0.5) ? a.cornerTicks : b.cornerTicks;
  return m;
}

MouthParams visemeByMood(const std::string& mood, int idx) {
  // Preston Blair inspired cartoon visemes anchored around the classic D-shape
  static const MouthParams D_WIDE   {false, 22.5, -5.0,  1.5, 21.0, 0.05, 0.34, 0.00, 0.68, 0, true};
  static const MouthParams D_SMILE  {false, 24.0, -7.0, -1.0, 16.5, 0.00, 0.40, 0.00, 0.48, 0, true};
  static const MouthParams D_MID    {false, 18.5, -2.5,  1.0, 14.5, 0.10, 0.36, 0.00, 0.42, 0, true};
  static const MouthParams D_SOFT   {false, 15.0,  2.5,  1.0, 11.5, 0.20, 0.22, 0.00, 0.30, 0, false};
  static const MouthParams SAD_OPEN {false, 14.0,  5.5,  1.5, 13.0, 0.25, 0.12, 0.00, 0.28, 0, false};
  static const MouthParams SAD_OO   {false, 11.0,  4.0, -5.5, 12.5, 0.78, 0.00, 0.00, 0.26, 0, false};
  static const MouthParams SAD_SHUT {true,  14.0,  5.0, -4.0,  5.0, 0.00, 0.00, 0.00, 0.00, 0, false};
  static const MouthParams OO_VOWEL {false, 12.5,  0.0, -12.0, 16.0, 0.92, 0.16, 0.00, 0.46, 0, false};
  static const MouthParams GRIT_CON {false, 20.5, -2.0, -4.5,  9.5, 0.25, 0.52, 0.50, 0.00, 4, false};
  static const MouthParams CLOSED   {true,  14.5, -2.0,  4.0,  4.0, 0.00, 0.00, 0.00, 0.00, 0, false};

  static const std::array<MouthParams, 8> happySeq = {D_WIDE, D_SMILE, GRIT_CON, D_WIDE, OO_VOWEL, CLOSED, D_SMILE, D_MID};
  static const std::array<MouthParams, 8> angrySeq = {D_WIDE, GRIT_CON, D_MID, D_WIDE, OO_VOWEL, GRIT_CON, D_WIDE, D_MID};
  static const std::array<MouthParams, 8> worrySeq = {SAD_OPEN, SAD_OO, SAD_SHUT, D_SOFT, SAD_OPEN, SAD_OO, SAD_SHUT, D_SOFT};
  static const std::array<MouthParams, 8> calmSeq  = {D_MID, D_SMILE, CLOSED, D_WIDE, OO_VOWEL, GRIT_CON, D_MID, CLOSED};

  const auto& seq = (mood == "happy" || mood == "excited") ? happySeq
                  : (mood == "angry" || mood == "shout")   ? angrySeq
                  : (mood == "worried" || mood == "sad")   ? worrySeq
                                                           : calmSeq;
  uint32_t h = uint32_t(idx) * 2654435761u;
  uint32_t pick = (uint32_t(idx) + (h >> 29)) % 8u;
  return seq[pick];
}

MouthParams sampleLipsyncMouth(const std::string& mood, double t) {
  const double rate = 8.5;
  double ph = std::max(0.0, t) * rate;
  int step = (int)std::floor(ph);
  double frac = ph - step;
  MouthParams a = visemeByMood(mood, step);
  MouthParams b = visemeByMood(mood, step + 1);
  if (a.closed && b.closed) return a;
  if (a.closed != b.closed) {
    // Fast lip-parting rule: teeth & dark palate pop open right away so no thin black smudge occurs
    bool toOpen = a.closed && !b.closed;
    double snap = toOpen ? 0.14 : 0.86;
    if (frac < snap) return a;
    double k = smoothstep(snap, 1.0, frac);
    MouthParams m = toOpen ? b : a;
    double openAmt = toOpen ? lerp(0.55, 1.0, k) : lerp(1.0, 0.55, smoothstep(0.0, snap, frac));
    m.botY *= openAmt;
    return m;
  }
  return lerpMouth(a, b, smoothstep(0.0, 0.55, frac));
}

void drawDMouth(Canvas& c, double cx, double cy, const MouthParams& m) {
  if (m.closed) {
    c.beginPath();
    c.moveTo(cx - m.w, cy + m.cornerY);
    c.quadraticCurveTo(cx, cy + m.topBow + 4.5, cx + m.w, cy + m.cornerY);
    c.strokeStyle(INK);
    c.lineWidth(4.2);
    c.lineCap("round");
    c.stroke();
    return;
  }

  const double w = m.w;
  const double cY = cy + m.cornerY;
  const double tY = cy + m.topBow;
  const double bY = cy + m.botY;
  const double sideFlare = lerp(0.92, 1.02, m.roundO);

  auto traceContour = [&]() {
    c.beginPath();
    c.moveTo(cx - w, cY);
    c.quadraticCurveTo(cx, tY, cx + w, cY);
    c.bezierCurveTo(cx + w * sideFlare, lerp(cY, bY, 0.64), cx + w * 0.56, bY, cx, bY);
    c.bezierCurveTo(cx - w * 0.56, bY, cx - w * sideFlare, lerp(cY, bY, 0.64), cx - w, cY);
    c.closePath();
  };

  const double topMin = std::min(cY, tY);
  const double span = std::max(6.0, bY - topMin);

  // 1. Deep burgundy mouth interior gradient (never flat monochrome)
  traceContour();
  Gradient bg = c.createLinearGradient(cx, topMin, cx, bY);
  bg.addColorStop(0.0, "#2c080c");
  bg.addColorStop(0.55, "#4c1218");
  bg.addColorStop(1.0, "#681b23");
  c.fillStyle(Paint(bg));
  c.fill();

  // 2. Clipped tongue + sculpted upper/lower teeth rows
  c.save();
  traceContour();
  c.clip();

  if (m.tongue > 0.05) {
    double tgTop = bY - span * (0.34 * m.tongue);
    double tgW = w * lerp(0.70, 0.62, m.roundO);
    c.beginPath();
    c.moveTo(cx - tgW, bY + 6.0);
    c.bezierCurveTo(cx - tgW * 0.85, tgTop - 2.0, cx - tgW * 0.22, tgTop - 4.0, cx, tgTop + 1.5);
    c.bezierCurveTo(cx + tgW * 0.22, tgTop - 4.0, cx + tgW * 0.85, tgTop - 2.0, cx + tgW, bY + 6.0);
    c.closePath();
    c.fillStyle("#ee6a78");
    c.fill();
    c.strokeStyle("#7d2029");
    c.lineWidth(1.8);
    c.stroke();
    inkLine(c, {cx, tgTop + 2.5}, {cx, bY - 1.5}, "rgba(184,60,74,0.55)", 1.6);
  }

  if (m.teethTop > 0.04) {
    double teethBotY = topMin + span * m.teethTop + 2.0;
    c.beginPath();
    c.moveTo(cx - w - 3.0, topMin - 6.0);
    c.lineTo(cx + w + 3.0, topMin - 6.0);
    c.lineTo(cx + w + 3.0, teethBotY - 1.5);
    c.quadraticCurveTo(cx, teethBotY + 2.5, cx - w - 3.0, teethBotY - 1.5);
    c.closePath();
    c.fillStyle("#fffaf0");
    c.fill();
    c.strokeStyle("#4a2a2e");
    c.lineWidth(1.6);
    c.stroke();

    if (m.toothDivs > 1) {
      for (int i = 1; i < m.toothDivs; i++) {
        double u = (double(i) / m.toothDivs - 0.5) * 1.72 * w;
        inkLine(c, {cx + u, topMin - 2.0}, {cx + u * 0.96, teethBotY + 1.0}, "rgba(42,24,28,0.55)", 1.8);
      }
    }
  }

  if (m.teethBot > 0.04) {
    double botTopY = bY - span * m.teethBot;
    c.beginPath();
    c.moveTo(cx - w - 3.0, bY + 6.0);
    c.lineTo(cx - w - 3.0, botTopY + 1.5);
    c.quadraticCurveTo(cx, botTopY - 2.5, cx + w + 3.0, botTopY + 1.5);
    c.lineTo(cx + w + 3.0, bY + 6.0);
    c.closePath();
    c.fillStyle("#fffaf0");
    c.fill();
    c.strokeStyle("#4a2a2e");
    c.lineWidth(1.6);
    c.stroke();

    if (m.toothDivs > 1) {
      for (int i = 1; i < m.toothDivs; i++) {
        double u = (double(i) / m.toothDivs - 0.5) * 1.72 * w;
        inkLine(c, {cx + u * 0.96, botTopY}, {cx + u, bY + 2.0}, "rgba(42,24,28,0.55)", 1.8);
      }
    }
  }

  c.restore();

  // 3. Clean unified ink lip outline + subtle corner smile ticks
  traceContour();
  c.strokeStyle(INK);
  c.lineWidth(4.0);
  c.lineJoin("round");
  c.lineCap("round");
  c.stroke();

  if (m.cornerTicks && m.roundO < 0.3) {
    for (double sx : {-1.0, 1.0}) {
      c.beginPath();
      c.moveTo(cx + sx * (w - 1.0), cY);
      c.quadraticCurveTo(cx + sx * (w + 3.5), cY - 2.5, cx + sx * (w + 4.5), cY - 5.5);
      c.strokeStyle(INK);
      c.lineWidth(2.6);
      c.lineCap("round");
      c.stroke();
    }
  }
}

// ================================================================== head, temple-wrapped hair & clean Ball eyes
void drawHeadAndFace(Canvas& c, const RigSpec& s, vec2 headC, double yaw, double tilt,
                     const std::string& face, vec2 gaze, double blink, double browL, double browR,
                     const std::string& talk, double t, double sweat) {
  c.save();
  c.translate(headC.x, headC.y);
  c.rotate(rad(tilt));
  c.scale(s.headScale, s.headScale);

  double rx = HEAD_R, ry = HEAD_R * 0.97;
  if (s.headShape == HeadShape::Oval) { rx *= 0.92; ry *= 1.07; }
  else if (s.headShape == HeadShape::Pear) { rx *= 1.02; }
  else if (s.age == AgeGroup::Baby) { rx *= 1.04; ry *= 0.96; }

  auto headShapePath = [&]() {
    if (s.headShape == HeadShape::Square) {
      c.beginPath();
      c.roundRect(-rx, -ry, rx * 2, ry * 2, 36);
    } else if (s.headShape == HeadShape::Pear) {
      c.beginPath();
      c.moveTo(0, -ry);
      c.bezierCurveTo(rx * 0.85, -ry, rx * 0.95, 0, rx * 1.06, ry * 0.45);
      c.quadraticCurveTo(rx * 0.8, ry, 0, ry);
      c.quadraticCurveTo(-rx * 0.8, ry, -rx * 1.06, ry * 0.45);
      c.bezierCurveTo(-rx * 0.95, 0, -rx * 0.85, -ry, 0, -ry);
      c.closePath();
    } else {
      c.beginPath();
      c.ellipse(0, 0, rx, ry, 0, 0, 2 * PI);
    }
  };

  // Back hair layer (wraps behind ears/skull; side curtains flare cleanly at sides, never like a chinstrap under the chin)
  if (s.hair == HairStyle::Bob || s.hair == HairStyle::LongWavy) {
    bool isLong = (s.hair == HairStyle::LongWavy);
    filledEllipse(c, -yaw * 10, -2, rx + (isLong ? 22 : 20), ry + 4, 0, INK);
    filledEllipse(c, -yaw * 10, -2, rx + (isLong ? 15 : 13), ry - 3, 0, s.hairDark);
    for (double sx : {-1.0, 1.0}) {
      double px = sx * (rx + (isLong ? 4 : -4)) - yaw * 8;
      double dropY = isLong ? 66.0 : 42.0;
      double rY = isLong ? 70.0 : 46.0;
      filledEllipse(c, px, dropY, isLong ? 27.0 : 26.0, rY, sx * -0.10, INK);
      filledEllipse(c, px, dropY, isLong ? 21.0 : 20.0, rY - 6.0, sx * -0.10, s.hairDark);
    }
  } else if (s.hair == HairStyle::Ponytail) {
    double px = -yaw * 20 + (yaw >= 0 ? -rx - 16 : rx + 16);
    filledEllipse(c, px, -8, 28, 44, yaw >= 0 ? -0.35 : 0.35, INK);
    filledEllipse(c, px, -8, 22, 37, yaw >= 0 ? -0.35 : 0.35, s.hairCol);
  } else if (s.hair == HairStyle::Pigtails) {
    for (double sx : {-1.0, 1.0}) {
      double px = sx * (rx + 18) - yaw * 14;
      filledEllipse(c, px, 2, 26, 40, sx * -0.35, INK);
      filledEllipse(c, px, 2, 20, 34, sx * -0.35, s.hairCol);
      drawTaperedWave(c, {px, -16}, {px + sx * 8, 2}, {px - sx * 4, 18}, {px + sx * 4, 30}, 3.6, 2.4, 0.4, INK, 10);
      filledCircle(c, sx * (rx + 2) - yaw * 10, -24, 9.5, s.trimCol, INK, 2.4);
    }
  } else if (s.hair == HairStyle::Quiff || s.hair == HairStyle::Curls || s.hair == HairStyle::Spiky || s.hair == HairStyle::SideSweep) {
    // Wrap hair down the sides/temples to ear height so it hugs the head like cast.jpg (not a floating beret!)
    filledEllipse(c, yaw * 6, -14, rx + 8, ry * 0.86, 0, INK);
    filledEllipse(c, yaw * 6, -14, rx + 2, ry * 0.80, 0, s.hairCol);
  }

  // Ears
  for (double sx : {-1.0, 1.0}) {
    filledEllipse(c, sx * (rx + 1), 8, 13, 17, 0, INK);
    filledEllipse(c, sx * (rx + 1), 8, 8, 12, 0, s.skin);
  }

  // Cut-out thickness shadow + outer ink contour
  c.save();
  c.translate(5.0, 6.0);
  headShapePath();
  c.fillStyle(INK);
  c.fill();
  c.restore();

  headShapePath();
  c.strokeStyle(INK);
  c.lineWidth(9.5);
  c.stroke();
  c.fillStyle(s.skin);
  c.fill();

  // Soft cool blue shade at edge + warm lit rim matching people_draw.cpp::shadeHead
  c.save();
  headShapePath();
  c.clip();
  Gradient g = c.createRadialGradient(-38, -32, 62, -38, -32, 152);
  g.addColorStop(0.0, "rgba(180,192,235,0)")
      .addColorStop(0.42, "rgba(180,192,235,0.14)")
      .addColorStop(0.72, "rgba(165,180,228,0.48)")
      .addColorStop(0.92, "rgba(140,162,224,0.84)")
      .addColorStop(1.0, "rgba(134,174,255,0.92)");
  c.fillStyle(Paint(g));
  c.fillRect(-rx - 20, -ry - 20, (rx + 20) * 2, (ry + 20) * 2);

  // Subtle warm peach rim catchlight on the lit left cheek
  c.beginPath();
  c.arc(0, 0, rx - 7, PI * 0.72, PI * 1.18);
  c.strokeStyle("rgba(240,176,128,0.52)");
  c.lineWidth(2.6);
  c.stroke();

  // Sideburn / temple hair inside head clip with pointed ear-side locks + hair shading
  if (s.hair == HairStyle::Quiff || s.hair == HairStyle::Spiky || s.hair == HairStyle::Curls || s.hair == HairStyle::SideSweep) {
    c.beginPath();
    c.moveTo(-rx - 6, 22);
    c.quadraticCurveTo(-rx + 12, 8, -rx + 16, -24);
    c.quadraticCurveTo(-rx + 24, -52, 0, -ry * 0.62);
    c.quadraticCurveTo(rx - 24, -52, rx - 16, -24);
    c.quadraticCurveTo(rx - 12, 8, rx + 6, 22);
    c.lineTo(rx + 16, -ry - 20);
    c.lineTo(-rx - 16, -ry - 20);
    c.closePath();
    fillHairShaded(c, -rx, -ry, rx, 10, s.hairCol, s.hairHi, s.hairDark);
    c.strokeStyle(INK);
    c.lineWidth(4.2);
    c.stroke();
    // Sideburn fiber strokes
    drawTaperedWave(c, {-rx + 16, -28}, {-rx + 10, -12}, {-rx + 11, 2}, {-rx + 8, 16}, 3.2, 2.2, 0.4, s.hairDark, 8);
    drawTaperedWave(c, {rx - 16, -28}, {rx - 10, -12}, {rx - 11, 2}, {rx - 8, 16}, 3.2, 2.2, 0.4, s.hairDark, 8);
  } else if (s.hair == HairStyle::Buzz || s.hair == HairStyle::Mohawk) {
    c.beginPath();
    c.ellipse(yaw * 8, -ry + 24, rx * 0.94, 34, 0, 0, 2 * PI);
    fillHairShaded(c, -rx, -ry, rx, -20, s.hairCol, s.hairHi, s.hairDark);
    // Fine short buzz hair hatch
    rng bz(29);
    for (int i = 0; i < 45; i++) {
      double bx = (bz() - 0.5) * rx * 1.5;
      double by = -ry + 8 + bz() * 34;
      inkLine(c, {bx, by}, {bx + 1.5, by + 3.5}, s.hairDark, 1.4);
    }
  }
  c.restore();

  // Top crest / fringe lock with wavy tapered hair fibers
  if (s.hair != HairStyle::Bald) {
    double fx = yaw * 14.0;
    if (s.hair == HairStyle::Quiff) {
      // Sculpted asymmetric quiff sweeping up into a crisp crest peak (matching cast.jpg Max)
      auto quiffPath = [&](double expand) {
        c.beginPath();
        c.moveTo(fx - 68 - expand, -ry + 32);
        c.bezierCurveTo(fx - 82 - expand, -ry - 18 - expand, fx - 24, -ry - 56 - expand, fx + 44, -ry - 60 - expand);
        c.lineTo(fx + 86 + expand, -ry - 34 - expand);
        c.lineTo(fx + 72 + expand, -ry - 22);
        c.lineTo(fx + 96 + expand, -ry - 8);
        c.bezierCurveTo(fx + 80 + expand, -ry + 24, fx + 36, -ry + 18, fx - 4, -ry + 18);
        c.quadraticCurveTo(fx - 40, -ry + 20, fx - 68 - expand, -ry + 32);
        c.closePath();
      };
      // Cut-out hair thickness offset
      c.save();
      c.translate(3.5, 4.0);
      quiffPath(5.0);
      c.fillStyle(INK);
      c.fill();
      c.restore();

      quiffPath(4.8);
      c.fillStyle(INK);
      c.fill();
      quiffPath(0.0);
      fillHairShaded(c, fx - 60, -ry - 48, fx + 84, -ry + 18, s.hairCol, s.hairHi, s.hairDark);

      // Glossy highlight wave + 5 wavy tapered hair fibers (root -> S-wave -> fine tip)
      drawTaperedWave(c, {fx - 52, -ry + 2}, {fx - 26, -ry - 32}, {fx + 18, -ry - 44}, {fx + 54, -ry - 34}, 2.0, 9.5, 1.0, s.hairHi, 14);
      drawTaperedWave(c, {fx - 56, -ry + 14}, {fx - 24, -ry - 16}, {fx + 14, -ry - 32}, {fx + 58, -ry - 26}, 4.8, 3.6, 0.5, INK, 14);
      drawTaperedWave(c, {fx - 28, -ry + 14}, {fx + 2, -ry - 10}, {fx + 32, -ry - 20}, {fx + 74, -ry - 14}, 4.4, 3.2, 0.5, INK, 14);
      drawTaperedWave(c, {fx + 6, -ry + 12}, {fx + 30, -ry - 2}, {fx + 52, -ry - 8}, {fx + 78, -ry - 2}, 4.0, 2.8, 0.4, INK, 12);
      drawTaperedWave(c, {fx - 40, -ry - 14}, {fx - 8, -ry - 34}, {fx + 28, -ry - 42}, {fx + 64, -ry - 30}, 2.4, 1.8, 0.3, s.hairDark, 12);
    } else if (s.hair == HairStyle::Spiky) {
      for (int i = -2; i <= 2; i++) {
        double sx0 = fx + i * 26;
        c.beginPath();
        c.moveTo(sx0 - 20, -ry + 24);
        c.quadraticCurveTo(sx0 - 6, -ry - 6, sx0 + i * 4, -ry - 28 - (i == 0 ? 12 : 0));
        c.quadraticCurveTo(sx0 + 10, -ry - 4, sx0 + 20, -ry + 24);
        c.closePath();
        c.strokeStyle(INK);
        c.lineWidth(7.0);
        c.stroke();
        fillHairShaded(c, sx0 - 16, -ry - 28, sx0 + 16, -ry + 16, s.hairCol, s.hairHi, s.hairDark);
        drawTaperedWave(c, {sx0 - 2, -ry + 16}, {sx0 - 4, -ry}, {sx0, -ry - 12}, {sx0 + i * 3, -ry - 22 - (i == 0 ? 10 : 0)}, 3.4, 2.2, 0.4, s.hairDark, 10);
      }
    } else if (s.hair == HairStyle::Curls) {
      for (int i = -3; i <= 3; i++) {
        double cx = fx + i * 24;
        double cy = -ry + 10 + std::fabs(i) * 5;
        filledCircle(c, cx, cy, 24, INK);
        c.beginPath();
        c.arc(cx, cy, 18.5, 0, 2 * PI);
        fillHairShaded(c, cx - 18, cy - 18, cx + 18, cy + 18, s.hairCol, s.hairHi, s.hairDark);
        // Spiral curl fiber inside each curl
        drawTaperedWave(c, {cx - 9, cy + 4}, {cx - 10, cy - 10}, {cx + 10, cy - 10}, {cx + 6, cy + 5}, 3.2, 2.4, 0.5, INK, 10);
        drawTaperedWave(c, {cx - 6, cy - 8}, {cx, cy - 12}, {cx + 8, cy - 8}, {cx + 10, cy}, 2.2, 1.6, 0.3, s.hairHi, 8);
      }
    } else if (s.hair == HairStyle::BabyCurl) {
      // Swooping top curl tuft for babies & toddlers
      drawTaperedWave(c, {fx - 6, -ry + 4}, {fx - 2, -ry - 32}, {fx + 32, -ry - 30}, {fx + 14, -ry - 10}, 10.5, 3.0, 0.55, s.hairCol, 14);
      drawTaperedWave(c, {fx + 2, -ry + 2}, {fx + 10, -ry - 16}, {fx + 24, -ry - 14}, {fx + 20, -ry - 2}, 6.5, 2.5, 0.45, s.hairCol, 10);
    } else if (s.hair == HairStyle::Mohawk) {
      // Bold center crest sweeping forward with tapered spike ribs
      auto mohawkPath = [&](double exP) {
        c.beginPath();
        c.moveTo(fx - 26 - exP, -ry + 18);
        c.quadraticCurveTo(fx - 34 - exP, -ry - 48 - exP, fx - 4, -ry - 62 - exP);
        c.lineTo(fx + 18, -ry - 56 - exP);
        c.quadraticCurveTo(fx + 36 + exP, -ry - 24, fx + 28 + exP, -ry + 18);
        c.closePath();
      };
      mohawkPath(4.5);
      c.fillStyle(INK);
      c.fill();
      mohawkPath(0.0);
      fillHairShaded(c, fx - 24, -ry - 58, fx + 26, -ry + 14, s.hairCol, s.hairHi, s.hairDark);
      drawTaperedWave(c, {fx - 10, -ry + 10}, {fx - 12, -ry - 20}, {fx - 4, -ry - 42}, {fx + 4, -ry - 54}, 2.0, 6.0, 1.2, s.hairHi, 12);
      drawTaperedWave(c, {fx + 4, -ry + 10}, {fx + 12, -ry - 18}, {fx + 14, -ry - 34}, {fx + 12, -ry - 48}, 3.6, 2.4, 0.4, INK, 12);
    } else if (s.hair == HairStyle::SideSweep) {
      // Diagonal emo/side-swept fringe lock with glossy wave strands
      auto sweepPath = [&](double exP) {
        c.beginPath();
        c.moveTo(-rx - 4 - exP, -ry + 28);
        c.bezierCurveTo(-rx * 0.6, -ry - 34 - exP, rx * 0.5, -ry - 34 - exP, rx + 8 + exP, -ry + 18);
        c.quadraticCurveTo(fx + 22, -ry + 36, -rx * 0.25 + fx, -ry + 24);
        c.quadraticCurveTo(-rx * 0.72, -ry + 42, -rx - 4 - exP, -ry + 28);
        c.closePath();
      };
      sweepPath(4.5);
      c.fillStyle(INK);
      c.fill();
      sweepPath(0.0);
      fillHairShaded(c, -rx, -ry - 24, rx, -ry + 28, s.hairCol, s.hairHi, s.hairDark);
      drawTaperedWave(c, {-rx * 0.7, -ry + 10}, {-10, -ry - 12}, {30, -ry - 8}, {rx * 0.78, -ry + 18}, 2.0, 8.0, 1.2, s.hairHi, 12);
      drawTaperedWave(c, {-rx * 0.55, -ry + 22}, {-8, -ry + 4}, {26, -ry + 10}, {rx * 0.64, -ry + 26}, 4.2, 2.8, 0.5, INK, 12);
      drawTaperedWave(c, {-rx * 0.8, -ry + 28}, {-rx * 0.65, -ry + 4}, {-rx * 0.35, -ry + 8}, {-rx * 0.2, -ry + 22}, 3.6, 2.2, 0.4, INK, 10);
    } else if (s.hair == HairStyle::LongWavy) {
      // Cascading center-parted front wave locks draping softly past temples
      c.beginPath();
      c.roundRect(-rx - 2, -ry - 8, rx * 2 + 4, 62, 28);
      c.fillStyle(INK);
      c.fill();
      c.beginPath();
      c.roundRect(-rx + 4, -ry - 2, rx * 2 - 8, 52, 24);
      fillHairShaded(c, -rx, -ry, rx, -16, s.hairCol, s.hairHi, s.hairDark);
      for (double sx : {-1.0, 1.0}) {
        drawTaperedWave(c, {fx, -ry + 10}, {sx * rx * 0.45, -ry - 6}, {sx * (rx - 4), -ry + 22}, {sx * (rx + 6), 34}, 5.5, 4.0, 0.8, s.hairCol, 14);
        drawTaperedWave(c, {fx + sx * 12, -ry + 12}, {sx * rx * 0.52, -ry + 2}, {sx * (rx - 6), -ry + 26}, {sx * (rx + 2), 28}, 3.4, 2.2, 0.4, INK, 12);
      }
      drawTaperedWave(c, {-rx * 0.6, -ry + 12}, {-12, -ry + 2}, {12, -ry + 2}, {rx * 0.6, -ry + 12}, 2.0, 6.0, 1.4, s.hairHi, 12);
    } else if (s.hair == HairStyle::Bob || s.hair == HairStyle::Ponytail || s.hair == HairStyle::Pigtails || s.hair == HairStyle::Bun) {
      if (s.hair == HairStyle::Bun) {
        double bx = yaw * 10.0, by = -ry - 24.0;
        filledCircle(c, bx, by, 30, INK);
        c.beginPath();
        c.arc(bx, by, 23.5, 0, 2 * PI);
        fillHairShaded(c, bx - 22, by - 22, bx + 22, by + 22, s.hairCol, s.hairHi, s.hairDark);
        drawTaperedWave(c, {bx - 16, by - 4}, {bx - 6, by - 18}, {bx + 12, by - 14}, {bx + 16, by + 4}, 3.4, 2.4, 0.5, INK, 10);
        c.beginPath();
        c.roundRect(bx - 24, by + 15, 48, 8, 4);
        c.fillStyle(s.trimCol);
        c.fill();
        c.strokeStyle(INK);
        c.lineWidth(2.4);
        c.stroke();
      }
      c.beginPath();
      c.roundRect(-rx - 1, -ry - 6, rx * 2 + 2, 58, 26);
      c.fillStyle(INK);
      c.fill();
      c.beginPath();
      c.roundRect(-rx + 5, -ry, rx * 2 - 10, 48, 22);
      fillHairShaded(c, -rx, -ry, rx, -20, s.hairCol, s.hairHi, s.hairDark);
      // Glossy fringe waves + fiber lines
      drawTaperedWave(c, {-rx + 26, -ry + 14}, {-20, -ry + 4}, {20, -ry + 4}, {rx - 26, -ry + 14}, 2.5, 6.5, 1.5, s.hairHi, 12);
      for (int i = -2; i <= 2; i++) {
        double bx = i * 26.0 + fx * 0.4;
        drawTaperedWave(c, {bx, -ry + 6}, {bx - 4, -ry + 20}, {bx + 3, -ry + 32}, {bx - 2, -ry + 44}, 3.0, 2.0, 0.4, INK, 10);
      }
      if (s.hair == HairStyle::Ponytail) {
        double px = -yaw * 20 + (yaw >= 0 ? -rx - 16 : rx + 16);
        drawTaperedWave(c, {px, -28}, {px + (yaw >= 0 ? -10 : 10), -6}, {px + (yaw >= 0 ? 6 : -6), 14}, {px - 2, 32}, 4.0, 2.8, 0.5, INK, 12);
      }
    }
  }

  // Facial features
  const double shiftX = yaw * 34.0;
  const double ex = 32.0;
  const double ey = 6.0;

  // Subtle warm cheeks (rosier and larger for kids/babies)
  double cheekR = s.age == AgeGroup::Baby ? 19.0 : s.age == AgeGroup::Kid ? 15.5 : 13.0;
  double cheekAlpha = s.age == AgeGroup::Baby ? 0.56 : 0.34;
  filledEllipse(c, shiftX - 46, ey + 24, cheekR, cheekR * 0.56, 0, s.age == AgeGroup::Baby ? "rgba(244,132,126,0.56)" : "rgba(242,148,136,0.34)");
  filledEllipse(c, shiftX + 46, ey + 24, cheekR, cheekR * 0.56, 0, s.age == AgeGroup::Baby ? "rgba(244,132,126,0.56)" : "rgba(242,148,136,0.34)");
  (void)cheekAlpha;

  // Eyes matching engine Ball style (scaled by eyeScale for bigger kid/baby eyes)
  const bool shock = (face == "shock" || face == "panic" || face == "surprised" || face == "spot" || face == "notice");
  const bool happyArc = (face == "happy" || face == "laugh");
  const bool worriedBrow = (face == "sad" || face == "nervous" || face == "panic");
  const bool angryBrow = (face == "angry" || face == "wince");
  const double es = s.eyeScale;
  for (int i = 0; i < 2; i++) {
    double sgn = i == 0 ? -1.0 : 1.0;
    double cx = shiftX + sgn * ex + clamp(gaze.x, -1, 1) * 4.5;
    double cy = ey + clamp(gaze.y, -1, 1) * 3.5;
    bool closed = (blink > 0.5) || (face == "wink" && i == 1);
    if (closed) {
      inkLine(c, {cx - 12 * es, cy + 2}, {cx + 12 * es, cy + 3}, INK, 4.6);
    } else if (happyArc) {
      c.beginPath();
      c.arc(cx, cy + 6, 12 * es, PI + 0.25, 2 * PI - 0.25);
      c.strokeStyle(INK);
      c.lineWidth(4.8);
      c.lineCap("round");
      c.stroke();
    } else if (face == "asleep") {
      c.beginPath();
      c.arc(cx, cy - 2, 12 * es, 0.25, PI - 0.25);
      c.strokeStyle(INK);
      c.lineWidth(4.4);
      c.lineCap("round");
      c.stroke();
    } else if (face == "wince") {
      inkLine(c, {cx - 10 * es, cy - 4}, {cx + 7 * es, cy + 1}, INK, 4.4);
      inkLine(c, {cx + 7 * es, cy + 1}, {cx - 10 * es, cy + 6}, INK, 4.4);
    } else if (face == "dazed") {
      double r0 = (i == 0 ? 13.0 : 10.5) * es;
      filledEllipse(c, cx, cy, r0, r0, 0, "#ffffff", INK, 3.2);
      c.beginPath();
      c.arc(cx, cy, r0 * 0.52, i * 1.2, i * 1.2 + 1.5 * PI);
      c.strokeStyle(INK);
      c.lineWidth(2.8);
      c.stroke();
      filledCircle(c, cx + sgn * 2.0, cy, 2.6 * es, INK);
    } else if (shock) {
      double pupR = (face == "surprised" || face == "spot" || face == "notice") ? 5.6 * es : 4.1 * es;
      filledEllipse(c, cx, cy, 12.2 * es, 15.2 * es, 0, "#ffffff", INK, 3.4);
      filledCircle(c, cx, cy, pupR, EYE_DARK);
      filledCircle(c, cx - 1.5, cy - 1.5, 1.8 * es, "#ffffff");
    } else {
      bool heavyLid = (face == "smug" || face == "suspicious" || face == "angry" || face == "tired");
      double ryBall = (face == "tired" ? 6.8 : heavyLid ? 8.5 : face == "sad" ? 9.5 : 11.5) * es;
      filledEllipse(c, cx, cy + 2, 8.2 * es, ryBall, 0, EYE_DARK);
      filledCircle(c, cx - 2.6 * es, cy - 2.2 * es, 2.8 * es, "#ffffff");
      if (s.age == AgeGroup::Baby || face == "sad") filledCircle(c, cx + 2.2 * es, cy + 3.2 * es, 1.5 * es, "#ffffff");
      if (heavyLid) {
        double tiltLid = face == "angry" ? sgn * -3.5 : 0.0;
        inkLine(c, {cx - 12 * es, cy - 4 + tiltLid}, {cx + 12 * es, cy - 4 - tiltLid}, INK, 4.4);
      } else if (face == "sad") {
        inkLine(c, {cx - 12 * es, cy - 2 + sgn * -3.0}, {cx + 12 * es, cy - 2 + sgn * 3.0}, INK, 3.8);
      } else {
        c.beginPath();
        c.arc(cx, cy + 1, 12.5 * es, PI + 0.35, 2 * PI - 0.35);
        c.strokeStyle(INK);
        c.lineWidth(4.2);
        c.lineCap("round");
        c.stroke();
      }
    }
  }

  // Brows
  double bl = browL, br = browR;
  if (shock || face == "laugh" || face == "happy") { bl += 9; br += 9; }
  if (face == "surprised") { bl -= 8; br += 6; }
  else if (face == "suspicious") { br += 12; bl -= 5; }
  else if (face == "smug" || face == "wink") { br += 8; bl -= 3; }
  else if (face == "dazed") { bl -= 6; br += 10; }
  else if (face == "tired" || face == "deadpan") { bl -= 5; br -= 5; }
  double yLOuter = ey - 22 - bl + (worriedBrow ? 5 : 0);
  double yLInner = ey - 24 - bl + (angryBrow ? 9 : worriedBrow ? -6 : 0);
  double yRInner = ey - 24 - br + (angryBrow ? 9 : worriedBrow ? -6 : 0);
  double yROuter = ey - 22 - br + (worriedBrow ? 5 : 0);
  inkLine(c, {shiftX - ex - 14, yLOuter}, {shiftX - ex + 12, yLInner}, INK, 5.6);
  inkLine(c, {shiftX + ex - 12, yRInner}, {shiftX + ex + 14, yROuter}, INK, 5.6);

  // Crisp eyewear tinted with s.eyewearCol
  const std::string& gCol = s.eyewearCol.empty() ? std::string("#504446") : s.eyewearCol;
  if (s.eyewear == Eyewear::RoundGlasses) {
    for (double sx : {-1.0, 1.0}) {
      c.beginPath();
      c.arc(shiftX + sx * ex, ey + 2, 21.0, 0, 2 * PI);
      c.fillStyle("rgba(228,238,242,0.16)");
      c.fill();
      c.strokeStyle(gCol);
      c.lineWidth(3.4);
      c.stroke();
    }
    inkLine(c, {shiftX - 11, ey + 1}, {shiftX + 11, ey + 1}, gCol, 3.2);
  } else if (s.eyewear == Eyewear::SquareGlasses) {
    for (double sx : {-1.0, 1.0}) {
      c.beginPath();
      c.roundRect(shiftX + sx * ex - 21, ey - 14, 42, 30, 6);
      c.strokeStyle(gCol);
      c.lineWidth(3.6);
      c.stroke();
    }
    inkLine(c, {shiftX - 11, ey}, {shiftX + 11, ey}, gCol, 3.2);
  } else if (s.eyewear == Eyewear::Shades) {
    for (double sx : {-1.0, 1.0}) {
      c.beginPath();
      c.roundRect(shiftX + sx * ex - 24, ey - 14, 48, 28, 8);
      c.fillStyle("#1a1e2a");
      c.fill();
      c.strokeStyle(INK);
      c.lineWidth(3.6);
      c.stroke();
      inkLine(c, {shiftX + sx * ex - 13, ey - 6}, {shiftX + sx * ex - 2, ey + 5}, "rgba(255,255,255,0.42)", 2.8);
    }
    inkLine(c, {shiftX - 8, ey - 5}, {shiftX + 8, ey - 5}, INK, 4.0);
  } else if (s.eyewear == Eyewear::Visor) {
    c.beginPath();
    c.roundRect(shiftX - ex - 25, ey - 14, ex * 2 + 50, 28, 12);
    c.fillStyle(s.eyewearCol);
    c.fill();
    c.strokeStyle(INK);
    c.lineWidth(3.8);
    c.stroke();
    inkLine(c, {shiftX - ex - 8, ey - 6}, {shiftX - ex + 8, ey + 6}, "rgba(140,235,255,0.52)", 3.2);
    inkLine(c, {shiftX + 6, ey - 6}, {shiftX + 24, ey + 6}, "rgba(140,235,255,0.42)", 3.0);
  } else if (s.eyewear == Eyewear::Monocle) {
    double mx = shiftX + ex;
    c.beginPath();
    c.arc(mx, ey + 2, 22.0, 0, 2 * PI);
    c.fillStyle("rgba(232,244,248,0.22)");
    c.fill();
    c.strokeStyle("#d4a644");
    c.lineWidth(3.8);
    c.stroke();
    c.beginPath();
    c.moveTo(mx + 20, ey + 8);
    c.quadraticCurveTo(mx + 26, ey + 34, mx + 12, ey + 56);
    c.strokeStyle("#d4a644");
    c.lineWidth(2.4);
    c.stroke();
  }

  // Facial hair
  if (s.facialHair == FacialHair::Moustache) {
    filledEllipse(c, shiftX - 15, ey + 31, 18, 7.8, -0.22, s.hairCol, INK, 3.2);
    filledEllipse(c, shiftX + 15, ey + 31, 18, 7.8, 0.22, s.hairCol, INK, 3.2);
  } else if (s.facialHair == FacialHair::Beard) {
    c.beginPath();
    c.arc(shiftX, ey + 26, 46, 0.1, PI - 0.1);
    c.fillStyle(s.hairCol);
    c.fill();
    c.strokeStyle(INK);
    c.lineWidth(3.6);
    c.stroke();
  } else if (s.facialHair == FacialHair::Stubble) {
    for (int i = -5; i <= 5; i++) filledCircle(c, shiftX + i * 7.0, ey + 44 + std::abs(i) * 2.0, 1.8, "rgba(80,70,70,0.45)");
  }

  // Mouth (or pacifier for baby)
  double my = ey + 42.0;
  if (s.pacifier) {
    filledEllipse(c, shiftX, my, 19.0, 14.0, 0, "#8fd6ff", INK, 3.4);
    filledCircle(c, shiftX, my + 2, 7.5, "#f5d76e", INK, 2.4);
    c.beginPath();
    c.arc(shiftX, my + 12, 11.0, 0, 2 * PI);
    c.strokeStyle("#f5f0e6");
    c.lineWidth(4.5);
    c.stroke();
    c.strokeStyle(INK);
    c.lineWidth(1.8);
    c.stroke();
  } else if (!talk.empty() && talk != "off") {
    drawDMouth(c, shiftX, my - 3.0, sampleLipsyncMouth(talk, t));
  } else if (face == "shock") {
    MouthParams mShock{false, 15.5, 0.0, -15.0, 20.0, 0.95, 0.16, 0.0, 0.45, 0, false};
    drawDMouth(c, shiftX, my - 2.0, mShock);
  } else if (face == "surprised" || face == "spot" || face == "notice") {
    MouthParams mOh{false, 10.0, 0.0, -9.5, 11.5, 0.96, 0.0, 0.0, 0.28, 0, false};
    drawDMouth(c, shiftX, my, mOh);
  } else if (face == "laugh") {
    MouthParams mLaugh{false, 26.0, -8.0, -2.0, 21.0, 0.0, 0.34, 0.0, 0.65, 0, true};
    drawDMouth(c, shiftX, my - 4.0, mLaugh);
  } else if (face == "happy" || face == "cheerful") {
    MouthParams mHappy{false, 23.5, -7.0, -1.5, 17.5, 0.0, 0.36, 0.0, 0.56, 0, true};
    drawDMouth(c, shiftX, my - 4.0, mHappy);
  } else if (face == "grin") {
    MouthParams mGrin{false, 26.5, -8.5, 3.5, 14.5, 0.0, 0.48, 0.46, 0.0, 5, true};
    drawDMouth(c, shiftX, my - 4.0, mGrin);
  } else if (face == "angry" || face == "panic" || face == "wince") {
    MouthParams mGrit{false, 21.5, -1.0, -4.0, 10.5, 0.22, 0.52, 0.50, 0.0, 5, false};
    drawDMouth(c, shiftX, my - 1.0, mGrit);
  } else if (face == "nervous") {
    c.beginPath();
    c.moveTo(shiftX - 18, my + 3);
    c.lineTo(shiftX - 10, my - 4);
    c.lineTo(shiftX - 2, my + 4);
    c.lineTo(shiftX + 6, my - 3);
    c.lineTo(shiftX + 14, my + 3);
    c.lineTo(shiftX + 18, my);
    c.strokeStyle(INK);
    c.lineWidth(4.2);
    c.lineCap("round");
    c.lineJoin("round");
    c.stroke();
  } else if (face == "dazed") {
    c.beginPath();
    c.moveTo(shiftX - 16, my + 2);
    c.bezierCurveTo(shiftX - 6, my - 10, shiftX + 6, my + 12, shiftX + 16, my - 3);
    c.strokeStyle(INK);
    c.lineWidth(4.2);
    c.lineCap("round");
    c.stroke();
  } else if (face == "smug" || face == "wink" || face == "content") {
    c.beginPath();
    c.moveTo(shiftX - 16, my - 2);
    c.quadraticCurveTo(shiftX + 1, my + 11, shiftX + 19, my - 7);
    c.strokeStyle(INK);
    c.lineWidth(4.4);
    c.lineCap("round");
    c.stroke();
  } else if (face == "sad") {
    c.beginPath();
    c.moveTo(shiftX - 16, my + 6);
    c.quadraticCurveTo(shiftX, my - 8, shiftX + 16, my + 6);
    c.strokeStyle(INK);
    c.lineWidth(4.2);
    c.lineCap("round");
    c.stroke();
  } else if (face == "asleep" || face == "tired") {
    filledCircle(c, shiftX, my + 2, face == "asleep" ? 4.8 : 3.2, EYE_DARK);
  } else {
    inkLine(c, {shiftX - 14, my}, {shiftX + 14, my}, INK, 4.2);
  }

  double autoSweat = (sweat > 0.1) ? sweat : (face == "panic" || face == "nervous") ? 0.85 : 0.0;
  if (autoSweat > 0.1) {
    double sy = -24 + std::fmod(t * 28.0, 26.0);
    filledEllipse(c, rx - 18, sy, 7.5 * autoSweat, 12.0 * autoSweat, 0.18, "#8fd6ff", INK, 2.5);
  }

  c.restore();
}

}  // namespace

// ================================================================== presets
RigSpec presetMaxRig() {
  RigSpec r;
  r.name = "max_rig";
  r.hair = HairStyle::Quiff;
  r.eyewear = Eyewear::RoundGlasses;
  r.upper = UpperStyle::Jacket;
  r.shoulder = ShoulderStyle::Rounded;
  r.sleeve = SleeveStyle::Long;
  r.topCol = "#127a7c";
  r.topShade = "#0a4d50";
  r.handStyle = HandStyle::Cartoon4;
  r.lower = LowerStyle::Pants;
  r.lowerCol = "#2e3550";
  r.lowerShade = "#1d2236";
  r.shoes = ShoeStyle::Sneakers;
  r.shoeCol = "#d94534";
  return r;
}

RigSpec presetIvyRig() {
  RigSpec r;
  r.name = "ivy_rig";
  r.scale = 0.96;
  r.shoulderW = 54.0;
  r.waistW = 48.0;
  r.hipW = 68.0;
  r.hair = HairStyle::Bob;
  r.hairCol = "#3f3552";
  r.hairDark = "#231c33";
  r.hairHi = "#6a5c8c";
  r.upper = UpperStyle::Coat;
  r.shoulder = ShoulderStyle::Sloped;
  r.sleeve = SleeveStyle::Rolled;
  r.topCol = "#e8625a";
  r.topShade = "#a23934";
  r.trimCol = "#f6dfb4";
  r.handStyle = HandStyle::Cartoon5;
  r.lower = LowerStyle::Skirt;
  r.lowerCol = "#3c3b52";
  r.lowerShade = "#272638";
  r.shoes = ShoeStyle::Boots;
  r.shoeCol = "#5a392c";
  return r;
}

RigSpec presetGusRig() {
  RigSpec r;
  r.name = "gus_rig";
  r.scale = 0.94;
  r.shoulderW = 68.0;
  r.waistW = 74.0;
  r.hipW = 76.0;
  r.headShape = HeadShape::Pear;
  r.hair = HairStyle::Buzz;
  r.hairCol = "#c8c5d0";
  r.hairDark = "#9893a3";
  r.facialHair = FacialHair::Moustache;
  r.upper = UpperStyle::Cardigan;
  r.shoulder = ShoulderStyle::Padded;
  r.sleeve = SleeveStyle::Rolled;
  r.topCol = "#dfa632";
  r.topShade = "#9d6e14";
  r.trimCol = "#7a4d24";
  r.handStyle = HandStyle::Mitten;
  r.lower = LowerStyle::Cargo;
  r.lowerCol = "#5a5343";
  r.lowerShade = "#3b362b";
  r.shoes = ShoeStyle::Loafers;
  r.shoeCol = "#6b4228";
  return r;
}

RigSpec presetLeoRig() {
  RigSpec r;
  r.name = "leo_rig";
  r.hair = HairStyle::Curls;
  r.hairCol = "#4c352c";
  r.hairDark = "#2a1b18";
  r.hairHi = "#775243";
  r.upper = UpperStyle::Striped;
  r.shoulder = ShoulderStyle::Square;
  r.sleeve = SleeveStyle::Short;
  r.topCol = "#f3ead8";
  r.topShade = "#2f4a86";
  r.handStyle = HandStyle::Cartoon4;
  r.lower = LowerStyle::Shorts;
  r.lowerCol = "#3a4f78";
  r.lowerShade = "#253452";
  r.shoes = ShoeStyle::Sandals;
  r.shoeCol = "#8a5a32";
  return r;
}

RigSpec presetBuilderRig() {
  RigSpec r;
  r.name = "builder_rig";
  r.shoulderW = 70.0;
  r.waistW = 60.0;
  r.hipW = 66.0;
  r.headShape = HeadShape::Square;
  r.hair = HairStyle::Spiky;
  r.hairCol = "#2e2420";
  r.hairDark = "#181210";
  r.hairHi = "#5e463a";
  r.eyewear = Eyewear::Shades;
  r.upper = UpperStyle::Hoodie;
  r.shoulder = ShoulderStyle::Square;
  r.sleeve = SleeveStyle::Sleeveless;
  r.topCol = "#f08a3c";
  r.topShade = "#b85c1e";
  r.handStyle = HandStyle::Cartoon5;
  r.lower = LowerStyle::Joggers;
  r.lowerCol = "#353c4a";
  r.lowerShade = "#222732";
  r.shoes = ShoeStyle::Boots;
  r.shoeCol = "#d99b26";
  return r;
}

RigSpec presetKidRig() {
  RigSpec r;
  r.name = "kid_rig";
  r.age = AgeGroup::Kid;
  r.scale = 0.72;
  r.headScale = 1.15;
  r.eyeScale = 1.12;
  r.torsoH = 148.0;
  r.shoulderW = 54.0;
  r.waistW = 50.0;
  r.hipW = 58.0;
  r.legLen = 176.0;
  r.armLen = 148.0;
  r.hair = HairStyle::Pigtails;
  r.hairCol = "#8a4224";
  r.hairDark = "#522412";
  r.hairHi = "#be643a";
  r.upper = UpperStyle::Overalls;
  r.shoulder = ShoulderStyle::Rounded;
  r.sleeve = SleeveStyle::Short;
  r.topCol = "#3a60a8";
  r.topShade = "#264078";
  r.topAccent = "#f7efdd";
  r.trimCol = "#f06878";
  r.handStyle = HandStyle::Cartoon4;
  r.lower = LowerStyle::Shorts;
  r.lowerCol = "#3a60a8";
  r.lowerShade = "#264078";
  r.shoes = ShoeStyle::Sneakers;
  r.shoeCol = "#e85048";
  return r;
}

RigSpec presetBabyRig() {
  RigSpec r;
  r.name = "baby_rig";
  r.age = AgeGroup::Baby;
  r.scale = 0.50;
  r.headScale = 1.34;
  r.eyeScale = 1.24;
  r.torsoH = 112.0;
  r.shoulderW = 48.0;
  r.waistW = 54.0;
  r.hipW = 60.0;
  r.legLen = 104.0;
  r.armLen = 108.0;
  r.pacifier = true;
  r.hair = HairStyle::BabyCurl;
  r.hairCol = "#b87438";
  r.hairDark = "#78461c";
  r.hairHi = "#e09c5a";
  r.upper = UpperStyle::Onesie;
  r.shoulder = ShoulderStyle::Rounded;
  r.sleeve = SleeveStyle::Short;
  r.topCol = "#9bd8f0";
  r.topShade = "#6fb2d0";
  r.topAccent = "#ffffff";
  r.trimCol = "#f4b45c";
  r.handStyle = HandStyle::Mitten;
  r.lower = LowerStyle::Diaper;
  r.lowerCol = "#f7f5f0";
  r.lowerShade = "#dce2ea";
  r.shoes = ShoeStyle::Booties;
  r.shoeCol = "#f4a6b8";
  r.soleCol = "#ffffff";
  return r;
}

// ================================================================== ModularActor implementation
struct ModularActor::Impl {
  RigSpec spec;
  RigOpt opt;
  std::vector<RigKey> keys;
  std::vector<double> blinks;

  N pivot, card, shadow;
  Tex tex;
  Mat mat;
  double cardW = 2.0, cardH = 2.66;

  Impl(RigSpec s, RigOpt o) : spec(std::move(s)), opt(o) {
    pivot = group();
    tex = std::make_shared<Texture>(opt.texW, opt.texH);
    mat = surf("#ffffff", {
                              .rough = 1.0,
                              .ink = 0.0,
                              .side = Side::Double,
                              .map = tex,
                              .alphaTest = 0.5,
                              .blend = Blend::Card,
                              .depthWrite = true,
                          });
    card = mesh(planeGeo(cardW, cardH), mat, {0, cardH * 0.5 - 0.14, 0});
    card->cast = false;
    card->receive = false;
    card->dynamic = true;
    pivot->add(card);

    if (opt.groundShadow) {
      auto smat = surf("#2a3552", {.rough = 1.0, .ink = 0.0, .opacity = 0.30, .blend = Blend::Alpha, .depthWrite = false});
      shadow = mesh(circleGeo(0.28, 24), smat, {0, 0.002, 0}, quat::axis({1, 0, 0}, -PI / 2));
      shadow->cast = false;
      shadow->receive = false;
      shadow->scl = {1.05 * spec.scale, 0.55 * spec.scale, 1.0};
      pivot->add(shadow);
    }
  }

  void drawFrame(double t, const Camera& cam, const vec3& worldPos, double heading) {
    Canvas& c = tex->c;
    c.clear();
    c.save();

    const double pxPerUnit = (cardH / opt.texH) > 0 ? (opt.texH * FIG_UNIT / cardH) * spec.scale : 1.0;
    const double cx = opt.texW * 0.5;
    const double footY = opt.texH * (1.0 - 0.14 / cardH);

    // Evaluate action timeline with lead-follow (eyes -> head -> body) and overshoot settle
    std::string face = "content", talk;
    vec2 gaze{0, 0};
    double yaw = 0, lean = 0, tilt = 0, pop = 0, squat = 0, browL = 0, browR = 0, sweat = 0;
    PosePreset basePose = poseTargets("relaxed", spec);
    vec2 armTargetL = basePose.handL, armTargetR = basePose.handR;
    HandPose hPoseL = spec.defaultHandL, hPoseR = spec.defaultHandR;
    std::optional<vec3> gripL, gripR;
    double gripOnL = 0, gripOnR = 0;

    vec3 at = opt.at;
    vec3 walkFrom = opt.at, walkTo = opt.at;
    double walkPower = 0, walkDist = 0, walkTime = 0, walkStride = 1.0, walkStrut = 0.0;
    bool walking = false;
    double blink = 0;

    for (const auto& k : keys) {
      if (t < k.t) break;
      double bodyW = reachWithSettle(k, t, 1.0, 1.0);
      double headW = reachWithSettle(k, t - (k.gaze && k.yaw && k.dur > 0 ? LEAD : 0.0), 0.85, 1.0);
      double lookW = reachWithSettle(k, t, 0.50, 1.5);
      double browW = reachWithSettle(k, t, 0.75, 2.2);

      if (!k.pose.empty()) {
        PosePreset p = poseTargets(k.pose, spec);
        armTargetL = armTargetL + (p.handL - armTargetL) * bodyW;
        armTargetR = armTargetR + (p.handR - armTargetR) * bodyW;
        if (bodyW > 0.45) {
          hPoseL = p.poseL;
          hPoseR = p.poseR;
        }
        lean = lerp(lean, p.lean, clamp(bodyW));
        tilt = lerp(tilt, p.tilt, clamp(bodyW));
        squat = lerp(squat, p.squat, clamp(bodyW));
        if (!k.gripL) gripOnL = lerp(gripOnL, 0.0, clamp(bodyW));
        if (!k.gripR) gripOnR = lerp(gripOnR, 0.0, clamp(bodyW));
      }
      if (!k.face.empty()) face = k.face;
      if (k.gaze) gaze = gaze + (*k.gaze - gaze) * clamp(lookW);
      if (k.yaw) yaw = lerp(yaw, *k.yaw, headW);
      if (k.lean) lean = lerp(lean, *k.lean, bodyW);
      if (k.tilt) tilt = lerp(tilt, *k.tilt, headW);
      if (k.pop) pop = lerp(pop, *k.pop, k.dur > 0 ? popAt(t - k.t) : 1.0);
      if (k.squat) squat = lerp(squat, *k.squat, clamp(bodyW));
      if (k.browL) browL = lerp(browL, *k.browL, browW);
      if (k.browR) browR = lerp(browR, *k.browR, browW);
      if (k.sweat) sweat = lerp(sweat, *k.sweat, clamp(bodyW));
      if (k.handPoseL) hPoseL = *k.handPoseL;
      if (k.handPoseR) hPoseR = *k.handPoseR;
      if (k.handL) {
        armTargetL = armTargetL + (*k.handL - armTargetL) * bodyW;
        gripOnL = lerp(gripOnL, 0.0, clamp(bodyW));
      }
      if (k.handR) {
        armTargetR = armTargetR + (*k.handR - armTargetR) * bodyW;
        gripOnR = lerp(gripOnR, 0.0, clamp(bodyW));
      }
      if (k.gripL) {
        gripL = k.gripL;
        gripOnL = lerp(gripOnL, 1.0, clamp(bodyW));
      }
      if (k.gripR) {
        gripR = k.gripR;
        gripOnR = lerp(gripOnR, 1.0, clamp(bodyW));
      }
      if (!k.talk.empty()) talk = (k.talk == "off") ? "" : k.talk;
      if (k.at) {
        vec3 prevAt = at;
        double wu = k.dur > 0 ? ease(clamp((t - k.t) / k.dur), k.ease.empty() ? "linear" : k.ease) : 1.0;
        at = mix(prevAt, *k.at, wu);
        if (k.walk && k.dur > 0) {
          double after = t - k.t - k.dur;
          if (after < 0.25) {
            walking = true;
            walkFrom = prevAt;
            walkTo = *k.at;
            walkDist = length(walkTo - walkFrom) * wu;
            walkTime = t - k.t;
            walkStride = k.stride;
            walkStrut = k.strut;
            walkPower = smoothstep(0.0, 0.20, t - k.t) * (1.0 - smoothstep(0.0, 0.25, after));
          }
        }
      }
    }

    // Manual or automatic blinks + subtle restless eye micro-glances
    for (double bt : blinks) blink = std::max(blink, blinkAt(t - bt));
    for (const auto& k : keys) if (k.blink) blink = std::max(blink, blinkAt(t - k.t));
    if (blinks.empty()) {
      double b = std::fmod(t + 1.37, 3.1);
      if (b < 0.134) blink = std::max(blink, b < 0.034 ? 0.55 : b < 0.1 ? 1.0 : 0.5);
    }
    {
      double q = (t + 0.7) / 0.85, n = std::floor(q), f = smoothstep(0.0, 0.07, q - n);
      auto spot = [](double i) { return vec2{std::sin(i * 12.9) * 0.08, std::sin(i * 7.7 + 2.0) * 0.04}; };
      gaze = gaze + spot(n - 1) + (spot(n) - spot(n - 1)) * f;
    }

    // Subtle organic breathing sway (never frozen)
    double breath = std::sin(t * 2.8) * 1.9;
    tilt += std::sin(t * 2.3 + 0.6) * 1.1 + std::sin(t * 5.7) * 0.3;
    lean += std::sin(t * 1.7 + 0.4) * 0.4;

    // -------------------------------------------------------------- Walk kinematics (camera-projected, distance-locked stride)
    double walkPhase = 0.0;
    double walkYaw = 0.0;
    double strideDirX = 1.0, strideFwdZ = 0.0;
    double bodyBobY = 0.0, headCounterY = 0.0;

    if (walking && walkPower > 0.001) {
      vec3 dir = length(walkTo - walkFrom) > 0.04 ? normalize(walkTo - walkFrom) : vec3{1, 0, 0};
      vec3 camR{std::cos(heading), 0, -std::sin(heading)};
      vec3 camF{std::sin(heading), 0, std::cos(heading)};
      strideDirX = dot(dir, camR);
      strideFwdZ = dot(dir, camF);
      double side = std::fabs(strideDirX);

      // Lock phase to distance traveled when moving (zero ice-skating!), else fallback to time
      double cycles = (length(walkTo - walkFrom) > 0.04) ? (walkDist / (0.64 * std::max(0.3, walkStride))) : (walkTime * 1.65 * walkStride);
      walkPhase = cycles * 2.0 * PI;

      double faceWalk = clamp(std::atan2(strideDirX, strideFwdZ) / 0.95, -1.15, 1.15);
      walkYaw = faceWalk * walkPower * 0.65;
      yaw = clamp(yaw + walkYaw, -1.2, 1.2);
      lean += strideDirX * 3.5 * walkPower - strideDirX * 7.0 * walkStrut * walkPower;
      tilt += std::sin(walkPhase) * (1.6 + 3.2 * walkStrut) * walkPower;
      bodyBobY = hipBob(walkPhase, walkPower, walkStrut);
      headCounterY = -bodyBobY * 0.35;  // head stabilizes against hip bob
      (void)side;
    }

    c.translate(cx, footY);
    c.scale(pxPerUnit, pxPerUnit);

    const double ankleY = -22.0;
    const double hipY = ankleY - spec.legLen * (1.0 - 0.18 * squat) + bodyBobY;
    const double neckY = hipY - spec.torsoH + breath - pop * 16.0 + headCounterY;
    const vec2 headC{std::sin(rad(lean)) * 16.0, neckY - HEAD_R * 0.94 * spec.headScale};

    // -------------------------------------------------------------- continuous 2-pass legs with heel-strike & toe-pitch
    const double sideWalk = walking ? std::fabs(strideDirX) * walkPower : 0.0;
    const double hipOffX = spec.hipW * 0.44 * (1.0 - 0.30 * sideWalk);
    const double swL = walkPower * std::sin(walkPhase);
    const double swR = -swL;
    const double airL = walkPower * std::max(0.0, std::cos(walkPhase));
    const double airR = walkPower * std::max(0.0, -std::cos(walkPhase));

    const double strideReachX = 50.0 * strideDirX;
    const double strideReachZ = 14.0 * strideFwdZ;
    const double liftHeight = 24.0 + 18.0 * walkStrut;

    vec2 hipL{-hipOffX, hipY + 4}, hipR{hipOffX, hipY + 4};
    vec2 ankL{-hipOffX * (1.0 - 0.32 * sideWalk) + swL * strideReachX, ankleY - airL * liftHeight - swL * strideReachZ};
    vec2 ankR{hipOffX * (1.0 - 0.32 * sideWalk) + swR * strideReachX, ankleY - airR * liftHeight - swR * strideReachZ};
    vec2 legEndL = ankL + vec2{0, -10};
    vec2 legEndR = ankR + vec2{0, -10};

    // Foot pitches naturally when swinging in the air, stays flat when planted on ground
    double shoeTiltL = airL * (-0.28 * strideDirX * (swL >= 0 ? -1.0 : 1.0));
    double shoeTiltR = airR * (-0.28 * strideDirX * (swR >= 0 ? -1.0 : 1.0));
    double faceL = (walking && std::fabs(strideDirX) > 0.35) ? (strideDirX >= 0 ? 1.0 : -1.0) : -1.0;
    double faceR = (walking && std::fabs(strideDirX) > 0.35) ? (strideDirX >= 0 ? 1.0 : -1.0) : 1.0;

    auto drawLeg = [&](vec2 hip, vec2 legEnd, vec2 ank, double sideSign, double air, double shoeTilt, double shoeFace) {
      auto legPts = sampleLegCurve(hip, legEnd, sideSign, squat, walking ? walkPower : 0.0, strideDirX, air, walkStrut, 12);
      if (spec.lower == LowerStyle::Shorts || spec.lower == LowerStyle::Skirt || spec.lower == LowerStyle::PleatedSkirt || spec.lower == LowerStyle::Diaper) {
        double legW = spec.age == AgeGroup::Baby ? 13.5 : 10.5;
        drawCurvedStrip(c, legPts, legW, legW - 2.2, spec.skin, "rgba(170,150,145,0.22)", 6.8, false);
        if (spec.lower == LowerStyle::Shorts) {
          std::vector<vec2> shPts(legPts.begin(), legPts.begin() + 6);
          drawCurvedStrip(c, shPts, 21.0, 18.5, spec.lowerCol, spec.lowerShade, 7.6, false);
        }
      } else {
        double wTop = spec.lower == LowerStyle::Cargo ? 22.0 : (spec.lower == LowerStyle::Joggers || spec.lower == LowerStyle::TrackPants) ? 19.5 : spec.lower == LowerStyle::Jeans ? 18.5 : 17.5;
        double wBot = (spec.lower == LowerStyle::Joggers || spec.lower == LowerStyle::TrackPants) ? 11.5 : spec.lower == LowerStyle::Cargo ? 18.0 : spec.lower == LowerStyle::Jeans ? 15.5 : 14.5;
        drawCurvedStrip(c, legPts, wTop, wBot, spec.lowerCol, spec.lowerShade, 7.8, false);
        inkLine(c, legPts[1], legPts[10], "rgba(255,255,255,0.12)", 1.3);
        drawTaperedWave(c, legPts[5] + vec2{-6, -2}, legPts[5] + vec2{-1, 2}, legPts[5] + vec2{3, 1}, legPts[5] + vec2{7, -1}, 1.2, 2.4, 0.4, "rgba(12,18,28,0.34)", 8);
        inkLine(c, {legEnd.x - wBot * 0.8, legEnd.y - 2}, {legEnd.x + wBot * 0.8, legEnd.y - 2}, "rgba(255,255,255,0.16)", 1.3);
        if (spec.lower == LowerStyle::Cargo) {
          vec2 mid = legPts[5];
          c.fillStyle(spec.lowerShade);
          c.fillRect(mid.x - 10, mid.y - 10, 20, 24);
          c.strokeStyle(INK);
          c.lineWidth(2.4);
          c.strokeRect(mid.x - 10, mid.y - 10, 20, 24);
        }
        if (spec.lower == LowerStyle::Joggers) {
          inkLine(c, {legEnd.x - 12, legEnd.y + 2}, {legEnd.x + 12, legEnd.y + 2}, spec.lowerShade, 6.0);
        }
        if (spec.lower == LowerStyle::Jeans) {
          c.setLineDash({3.5, 2.5});
          inkLine(c, {legPts[1].x + sideSign * (wTop * 0.45), legPts[1].y}, {legPts[11].x + sideSign * (wBot * 0.45), legPts[11].y}, "#e5b654", 1.8);
          c.setLineDash({});
          inkLine(c, {legEnd.x - wBot * 0.9, legEnd.y - 6}, {legEnd.x + wBot * 0.9, legEnd.y - 6}, spec.lowerShade, 7.5);
        }
        if (spec.lower == LowerStyle::TrackPants) {
          inkLine(c, {legPts[0].x + sideSign * (wTop * 0.52), legPts[0].y}, {legPts.back().x + sideSign * (wBot * 0.52), legPts.back().y}, spec.topAccent, 4.2);
          inkLine(c, {legEnd.x - 12, legEnd.y + 2}, {legEnd.x + 12, legEnd.y + 2}, spec.lowerShade, 5.5);
        }
      }
      drawShoe(c, ank, shoeFace, spec.shoes, spec.shoeCol, spec.soleCol, spec.skin, spec.sockCol, shoeTilt);
    };

    // Lock near/far leg draw order in 3/4 walk (matching engine/src/kit/people.cpp:207)
    bool farLegR = sideWalk > 0.35 && strideDirX > 0;
    bool farLegL = sideWalk > 0.35 && strideDirX < 0;
    if (farLegR || (!farLegL && airL > airR)) {
      drawLeg(hipR, legEndR, ankR, 1.0, airR, shoeTiltR, faceR);
      drawLeg(hipL, legEndL, ankL, -1.0, airL, shoeTiltL, faceL);
    } else {
      drawLeg(hipL, legEndL, ankL, -1.0, airL, shoeTiltL, faceL);
      drawLeg(hipR, legEndR, ankR, 1.0, airR, shoeTiltR, faceR);
    }

    if (spec.lower == LowerStyle::Diaper) {
      // Soft rounded diaper brief with side tabs
      c.beginPath();
      c.moveTo(-spec.hipW - 4, hipY - 2);
      c.lineTo(spec.hipW + 4, hipY - 2);
      c.quadraticCurveTo(spec.hipW + 10, hipY + 38, 12, hipY + 42);
      c.lineTo(0, hipY + 34);
      c.lineTo(-12, hipY + 42);
      c.quadraticCurveTo(-spec.hipW - 10, hipY + 38, -spec.hipW - 4, hipY - 2);
      c.closePath();
      c.strokeStyle(INK);
      c.lineWidth(7.5);
      c.lineJoin("round");
      c.stroke();
      c.fillStyle(spec.lowerCol);
      c.fill();
      for (double sx : {-1.0, 1.0}) {
        inkLine(c, {sx * (spec.hipW - 12), hipY + 10}, {sx * spec.hipW, hipY + 10}, spec.lowerShade, 5.0);
      }
    }

    if (spec.lower == LowerStyle::Skirt || spec.lower == LowerStyle::PleatedSkirt) {
      bool pleated = (spec.lower == LowerStyle::PleatedSkirt);
      double lenFrac = pleated ? 0.46 : 0.54;
      double flare = pleated ? 38.0 : 30.0;
      c.beginPath();
      c.moveTo(-spec.hipW + 2, hipY + 4);
      c.lineTo(spec.hipW - 2, hipY + 4);
      c.lineTo(spec.hipW + flare, hipY + spec.legLen * lenFrac);
      c.quadraticCurveTo(0, hipY + spec.legLen * (lenFrac + 0.06), -spec.hipW - flare, hipY + spec.legLen * lenFrac);
      c.closePath();
      c.strokeStyle(INK);
      c.lineWidth(9.0);
      c.lineJoin("round");
      c.stroke();
      c.fillStyle(spec.lowerCol);
      c.fill();
      if (pleated) {
        c.fillStyle(spec.trimCol);
        c.fillRect(-spec.hipW + 4, hipY + 4, (spec.hipW - 4) * 2, 14);
        for (int i = -3; i <= 3; i++) {
          inkLine(c, {i * 15.0, hipY + 18}, {i * 22.0, hipY + spec.legLen * lenFrac}, INK, 2.8);
          if (i % 2 == 0) inkLine(c, {i * 15.0 + 4, hipY + 20}, {i * 22.0 + 5, hipY + spec.legLen * lenFrac - 2}, spec.lowerShade, 6.0);
        }
      } else {
        for (int i = -2; i <= 2; i++) inkLine(c, {i * 18.0, hipY + 10}, {i * 26.0, hipY + spec.legLen * 0.52}, spec.lowerShade, 2.4);
      }
    }

    // -------------------------------------------------------------- arms (opposite counter-swing, depth-layered front/back + 3D grip)
    c.save();
    c.translate(0, hipY);
    c.rotate(rad(lean));
    c.translate(0, -hipY);

    // Natural 3/4 turn shoulder placement: near shoulder centers along side-torso seam; far shoulder tucks behind front chest
    double turnIn = 1.0 - 0.36 * sideWalk;
    double yawShift = clamp(yaw, -1.0, 1.0) * 14.0;
    double baseShL = (-spec.shoulderW + 8.0) * turnIn + yawShift * 0.45;
    double baseShR = (spec.shoulderW - 8.0) * turnIn + yawShift * 0.45;
    vec2 shL{lerp(baseShL, strideDirX > 0 ? -16.0 : 12.0 * strideDirX, sideWalk * 0.55), neckY + 24.0};
    vec2 shR{lerp(baseShR, strideDirX < 0 ? 16.0 : 12.0 * strideDirX, sideWalk * 0.55), neckY + 24.0};

    // During sideways walk, arms swing across a wide symmetric arc centered on each shoulder's plumb line
    double armSwingL = walkPower * std::sin(walkPhase + PI) * (52.0 + 18.0 * walkStrut) * strideDirX;
    double armSwingR = walkPower * std::sin(walkPhase) * (52.0 + 18.0 * walkStrut) * strideDirX;
    double armLiftL = walkPower * std::abs(std::sin(walkPhase + PI)) * (8.0 + 14.0 * walkStrut);
    double armLiftR = walkPower * std::abs(std::sin(walkPhase)) * (8.0 + 14.0 * walkStrut);

    double idleX = std::sin(t * 2.6 + 0.5) * 2.0;
    double idleY = std::sin(t * 2.9 + 1.1) * 1.4;

    double restBiasL = shL.x + (strideDirX < 0 ? 10.0 * strideDirX : 2.0 * strideDirX);
    double restBiasR = shR.x + (strideDirX > 0 ? 10.0 * strideDirX : 2.0 * strideDirX);
    vec2 walkRestL{lerp(armTargetL.x, restBiasL, sideWalk), armTargetL.y};
    vec2 walkRestR{lerp(armTargetR.x, restBiasR, sideWalk), armTargetR.y};
    vec2 targetL = vec2{0, neckY} + walkRestL + vec2{armSwingL + idleX, -armLiftL + idleY};
    vec2 targetR = vec2{0, neckY} + walkRestR + vec2{armSwingR - idleX, -armLiftR + idleY};
    if (walking && walkPower > 0.05 && !gripL && !gripR && std::fabs(armTargetL.y - armTargetR.y) < 2.0) {
      double reach = std::hypot(22.0, armTargetL.y - 24.0);
      targetL = targetL + (constrainArmReach(shL, targetL, reach) - targetL) * walkPower;
      targetR = targetR + (constrainArmReach(shR, targetR, reach) - targetR) * walkPower;
    }

    // Project 3D world-space gripL/gripR onto the character card plane via camera ray
    auto projectGrip = [&](std::optional<vec3> g, double on, vec2& target) {
      if (!g || on <= 0.01) return;
      vec3 X{std::cos(heading), 0, -std::sin(heading)};
      vec3 Z{std::sin(heading), 0, std::cos(heading)};
      vec3 ray = *g - cam.pos;
      double q = dot(ray, Z);
      if (std::fabs(q) < 1e-4) return;
      double far = dot(worldPos - cam.pos, Z) / q;
      if (far <= 0) return;
      vec3 h = cam.pos + ray * far - worldPos;
      vec2 want{dot(h, X) / (FIG_UNIT * spec.scale), -h.y / (FIG_UNIT * spec.scale)};
      target = target + (want - target) * on;
    };
    projectGrip(gripL, gripOnL, targetL);
    projectGrip(gripR, gripOnR, targetR);

    auto drawArm = [&](vec2 sh, vec2 wr, double sideSign, HandPose hp, bool isFar) {
      BowCurve curve = sampleBowArm(sh, wr, sideSign, spec.armLen, 16, walking ? strideDirX : 0.0, sideWalk);
      const std::string& outlineCol = isFar ? std::string("#3d2f36") : INK;
      drawCurvedStrip(c, curve.pts, 6.0, 5.2, outlineCol, "", 0.0, true);

      if (spec.sleeve != SleeveStyle::Sleeveless) {
        double frac = spec.sleeve == SleeveStyle::Long ? 1.0 : spec.sleeve == SleeveStyle::Rolled ? 0.56 : 0.36;
        int endIdx = std::max(2, (int)std::lround(frac * (curve.pts.size() - 1)));
        std::vector<vec2> sleevePts(curve.pts.begin(), curve.pts.begin() + endIdx + 1);
        double wEnd = spec.sleeve == SleeveStyle::Long ? 10.6 : 13.0;
        const std::string& fillCol = isFar ? spec.topShade : spec.topCol;
        drawCurvedStrip(c, sleevePts, 13.5, wEnd, fillCol, spec.topShade, 6.6, true);
        int midIdx = (int)sleevePts.size() / 2;
        drawTaperedWave(c, sleevePts[midIdx] + vec2{-sideSign * 5, -3}, sleevePts[midIdx] + vec2{0, 2}, sleevePts[midIdx] + vec2{sideSign * 4, 2}, sleevePts[midIdx] + vec2{sideSign * 6, -2}, 1.2, 2.5, 0.4, "rgba(12,24,36,0.30)", 8);
        for (size_t k = 2; k + 2 < sleevePts.size(); k += 3) {
          inkLine(c, sleevePts[k] + vec2{-sideSign * 3, -2}, sleevePts[k] + vec2{-sideSign * 1, 3}, "rgba(255,255,255,0.16)", 1.1);
        }

        vec2 endPt = sleevePts.back();
        vec2 tan = endPt - sleevePts[sleevePts.size() - 2];
        double cuffAng = std::atan2(tan.y, tan.x) + PI / 2.0;
        if (spec.sleeve == SleeveStyle::Rolled) {
          filledEllipse(c, endPt.x, endPt.y, 15.0, 8.2, cuffAng, spec.topAccent, outlineCol, 3.0);
        } else if (spec.sleeve == SleeveStyle::Short) {
          filledEllipse(c, endPt.x, endPt.y, 14.8, 6.4, cuffAng, spec.topShade, outlineCol, 2.8);
        }
      }

      double handAng = std::atan2(curve.endTangent.y, curve.endTangent.x);
      drawHand(c, wr, handAng, sideSign, spec.handStyle, hp, spec.skin);
    };

    // During sideways 3/4 walk: near arm (L when walking right, R when walking left) draws IN FRONT of torso; far arm behind
    bool frontL = sideWalk > 0.35 && strideDirX > 0;
    bool frontR = sideWalk > 0.35 && strideDirX < 0;
    bool farL = sideWalk > 0.35 && strideDirX < 0;
    bool farR = sideWalk > 0.35 && strideDirX > 0;
    if (!frontL) drawArm(shL, targetL, -1.0, hPoseL, farL);
    if (!frontR) drawArm(shR, targetR, 1.0, hPoseR, farR);

    drawTorsoAndShoulders(c, spec, neckY, hipY, yaw);

    if (frontL) drawArm(shL, targetL, -1.0, hPoseL, false);
    if (frontR) drawArm(shR, targetR, 1.0, hPoseR, false);

    drawHeadAndFace(c, spec, headC, yaw, tilt, face, gaze, blink, browL, browR, talk, t, sweat);

    c.restore();
    c.restore();

    tex->dirty = true;
  }

  vec3 posAt(double t) const {
    vec3 at = opt.at;
    for (const auto& k : keys) {
      if (t < k.t) break;
      if (k.at) {
        double wu = k.dur > 0 ? ease(clamp((t - k.t) / k.dur), k.ease.empty() ? "linear" : k.ease) : 1.0;
        at = mix(at, *k.at, wu);
      }
    }
    return at;
  }
};

ModularActor::ModularActor(RigSpec spec_, RigOpt opt_)
    : node(group()), spec(std::move(spec_)), impl(std::make_unique<Impl>(spec, opt_)) {
  node->name = spec.name;
  node->dynamic = true;
  node->pos = opt_.at;
  node->add(impl->pivot);
}

ModularActor::~ModularActor() = default;

ModularActor& ModularActor::key(RigKey k) {
  auto& l = impl->keys;
  l.insert(std::upper_bound(l.begin(), l.end(), k, [](const RigKey& a, const RigKey& b) { return a.t < b.t; }), std::move(k));
  return *this;
}

ModularActor& ModularActor::blink(std::vector<double> times) {
  impl->blinks.insert(impl->blinks.end(), times.begin(), times.end());
  return *this;
}

void ModularActor::live(World& w) {
  w.lateTick([this](double t, World& q) { update(t, q); });
}

void ModularActor::update(double t, World& w) {
  vec3 p = impl->posAt(t);
  node->pos = p;
  vec3 to = w.cam.pos - p;
  double d = std::remainder(std::atan2(to.x, to.z) - impl->opt.base, 2 * PI);
  double off = clamp(d * (1.0 - impl->opt.turn), -0.2, 0.2);
  double heading = impl->opt.base + d - off;
  impl->pivot->rot = quat::axis({0, 1, 0}, heading);

  impl->drawFrame(t, w.cam, p, heading);
}

}  // namespace studio::rig
