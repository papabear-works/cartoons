// Implementation of the modular 2.5D character rig library (no edits to engine/).
#include "custom_rig.h"
#include <algorithm>
#include <cmath>

namespace studio::rig {
namespace {

const std::string INK = "#191c26";
constexpr double FIG_UNIT = 0.0028;  // metres per figure unit (matches engine/src/kit/people.h)
constexpr double HEAD_R = 96.0;

// Small drawing helpers matching the 2.5D inked cut-out house style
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

// Analytical 2-bone IK in 2D canvas space (y down). bend = +1 bends right/outward, -1 bends left/inward.
vec2 solveIK(vec2 root, vec2 target, double len1, double len2, double bend) {
  vec2 d = target - root;
  double dist = clamp(length(d), std::fabs(len1 - len2) + 2.0, len1 + len2 - 1.0);
  double baseAng = std::atan2(d.y, d.x);
  double cosA = clamp((len1 * len1 + dist * dist - len2 * len2) / (2.0 * len1 * dist), -1.0, 1.0);
  double a = std::acos(cosA);
  double ang = baseAng + bend * a;
  return {root.x + std::cos(ang) * len1, root.y + std::sin(ang) * len1};
}

// Draw a tapered limb capsule with thick cut-out outline + shaded interior
void drawCapsule(Canvas& c, vec2 a, vec2 b, double w0, double w1, const std::string& fill, const std::string& shade, double inkW = 7.0) {
  vec2 d = b - a;
  double l = std::max(1.0, length(d));
  vec2 n{-d.y / l, d.x / l};

  auto poly = [&](double extra) {
    c.beginPath();
    c.moveTo(a.x + n.x * (w0 + extra), a.y + n.y * (w0 + extra));
    c.lineTo(b.x + n.x * (w1 + extra), b.y + n.y * (w1 + extra));
    c.lineTo(b.x - n.x * (w1 + extra), b.y - n.y * (w1 + extra));
    c.lineTo(a.x - n.x * (w0 + extra), a.y - n.y * (w0 + extra));
    c.closePath();
  };

  // Cut-out ink backing (dragged slightly down-right toward shade side)
  c.save();
  c.translate(3.5, 4.5);
  filledCircle(c, a.x, a.y, w0 + inkW * 0.55, INK);
  filledCircle(c, b.x, b.y, w1 + inkW * 0.55, INK);
  poly(inkW * 0.55);
  c.fillStyle(INK);
  c.fill();
  c.restore();

  // Main ink border
  filledCircle(c, a.x, a.y, w0 + inkW * 0.5, INK);
  filledCircle(c, b.x, b.y, w1 + inkW * 0.5, INK);
  poly(inkW * 0.5);
  c.fillStyle(INK);
  c.fill();

  // Lit fill
  filledCircle(c, a.x, a.y, w0, fill);
  filledCircle(c, b.x, b.y, w1, fill);
  poly(0);
  c.fillStyle(fill);
  c.fill();

  // Subtle shade band along lower/right side
  if (!shade.empty()) {
    c.beginPath();
    c.moveTo(a.x - n.x * (w0 * 0.2), a.y - n.y * (w0 * 0.2));
    c.lineTo(b.x - n.x * (w1 * 0.2), b.y - n.y * (w1 * 0.2));
    c.lineTo(b.x - n.x * (w1 * 0.9), b.y - n.y * (w1 * 0.9));
    c.lineTo(a.x - n.x * (w0 * 0.9), a.y - n.y * (w0 * 0.9));
    c.closePath();
    c.fillStyle(shade);
    c.fill();
  }
}

// Quadratic Bezier arm curve matching engine/src/kit/people_poses.cpp::bowArm (no stiff V-kink)
struct BowCurve {
  std::vector<vec2> pts;
  vec2 endTangent;
};

BowCurve sampleBowArm(vec2 sh, vec2 wr, double sideSign, double armLen, int segs = 16) {
  vec2 a = wr - sh;
  double L = std::max(1.0, length(a));
  double bend = 16.0 + 0.35 * std::max(0.0, armLen - L);
  vec2 perp{a.y / L, -a.x / L};
  if (perp.x * sideSign < 0) perp = perp * -1.0;  // always bow gracefully outward away from torso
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

// Smooth tapered ribbon along a sampled curve (with optional ink outline & shade band)
void drawCurvedStrip(Canvas& c, const std::vector<vec2>& pts, double w0, double w1, const std::string& fill, const std::string& shade, double inkW) {
  const int n = (int)pts.size();
  if (n < 2) return;
  std::vector<vec2> left(n), right(n), norm(n);
  for (int i = 0; i < n; i++) {
    vec2 d = pts[std::min(i + 1, n - 1)] - pts[std::max(i - 1, 0)];
    double l = std::max(1.0, length(d));
    norm[i] = {-d.y / l, d.x / l};
    double w = lerp(w0, w1, i / double(n - 1));
    left[i] = pts[i] + norm[i] * w;
    right[i] = pts[i] - norm[i] * w;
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
    // Cut-out ink shadow backing + outer ink border
    c.save();
    c.translate(3.0, 4.0);
    filledCircle(c, pts.front().x, pts.front().y, w0 + inkW * 0.55, INK);
    filledCircle(c, pts.back().x, pts.back().y, w1 + inkW * 0.55, INK);
    emitRibbon(inkW * 0.55);
    c.fillStyle(INK);
    c.fill();
    c.restore();

    filledCircle(c, pts.front().x, pts.front().y, w0 + inkW * 0.5, INK);
    filledCircle(c, pts.back().x, pts.back().y, w1 + inkW * 0.5, INK);
    emitRibbon(inkW * 0.5);
    c.fillStyle(INK);
    c.fill();
  }

  filledCircle(c, pts.front().x, pts.front().y, w0, fill);
  filledCircle(c, pts.back().x, pts.back().y, w1, fill);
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

// ================================================================== improved hands
void drawHand(Canvas& c, vec2 wrist, double dirAng, double sideSign, HandStyle style, HandPose pose, const std::string& skin) {
  if (style == HandStyle::InkBall) {
    filledCircle(c, wrist.x, wrist.y, 13.5, INK);
    return;
  }

  c.save();
  c.translate(wrist.x, wrist.y);
  c.rotate(dirAng);
  c.scale(1.0, sideSign);  // mirror cleanly for left vs right hand

  const double palmR = style == HandStyle::Mitten ? 14.5 : 13.0;
  auto finger = [&](double x0, double y0, double len, double w, double ang) {
    c.save();
    c.translate(x0, y0);
    c.rotate(ang);
    // ink silhouette
    c.beginPath();
    c.roundRect(-w, -w * 0.65, len + w * 2, w * 1.3, w * 0.65);
    c.fillStyle(INK);
    c.fill();
    // fill
    c.beginPath();
    c.roundRect(-w * 0.45, -w * 0.35, len + w * 0.9, w * 0.7, w * 0.35);
    c.fillStyle(skin);
    c.fill();
    c.restore();
  };

  if (style == HandStyle::Mitten) {
    filledEllipse(c, 10, 0, palmR + 4, palmR - 1, 0, INK);
    filledEllipse(c, 10, 0, palmR, palmR - 4.5, 0, skin);
    // Thumb bump
    finger(3, -10, 12, 6.2, -0.75);
    if (pose == HandPose::Point) finger(16, -2, 16, 4.8, 0.0);
    if (pose == HandPose::ThumbsUp) finger(4, -14, 15, 5.4, -1.45);
    c.restore();
    return;
  }

  // Cartoon4 / Cartoon5 articulated hands
  const int count = (style == HandStyle::Cartoon5) ? 4 : 3;  // main fingers excluding thumb
  const double spreadStart = count == 4 ? -9.0 : -7.5;
  const double spreadStep = count == 4 ? 6.0 : 7.5;

  // Palm outline + fill (cut-out feel)
  filledEllipse(c, 9.5, 0.5, palmR + 3.8, palmR + 2.2, 0, INK);
  filledEllipse(c, 9.5, 0.5, palmR - 0.5, palmR - 2.0, 0, skin);

  // Finger layouts by pose
  switch (pose) {
    case HandPose::Open:
    case HandPose::Wave: {
      for (int i = 0; i < count; i++) {
        double fy = spreadStart + i * spreadStep;
        double flen = (i == 1 ? 17.5 : i == count - 1 ? 13.0 : 15.5);
        finger(16, fy, flen, 4.6, (fy / 14.0) * 0.42);
      }
      finger(6, -11, 13.5, 5.0, -0.92);  // thumb
      break;
    }
    case HandPose::Point: {
      for (int i = 1; i < count; i++) finger(12, spreadStart + i * spreadStep, 6.5, 4.6, 0.25);
      finger(17, -5.5, 19.5, 4.7, -0.08);  // extended index
      finger(7, -10.5, 10.5, 4.8, -0.55);  // tucked thumb
      break;
    }
    case HandPose::Peace: {
      finger(17, -6.5, 18.5, 4.6, -0.26);
      finger(17, 0.5, 18.0, 4.6, 0.24);
      for (int i = 2; i < count; i++) finger(12, spreadStart + i * spreadStep, 6.0, 4.5, 0.3);
      finger(7, -9.5, 10.0, 4.7, -0.45);
      break;
    }
    case HandPose::ThumbsUp: {
      for (int i = 0; i < count; i++) finger(13, spreadStart + i * spreadStep, 6.0, 4.7, 0.15);
      finger(6, -13, 16.5, 5.2, -1.45);
      break;
    }
    case HandPose::Fist:
    case HandPose::Grip: {
      for (int i = 0; i < count; i++) {
        double fy = spreadStart + i * spreadStep;
        filledEllipse(c, 16.5, fy, 6.2, 4.6, 0, INK);
        filledEllipse(c, 16.5, fy, 3.6, 2.3, 0, skin);
      }
      finger(7, -9.5, 11.5, 4.8, -0.22);
      if (pose == HandPose::Grip) inkLine(c, {11, -6}, {11, 7}, "#9c7260", 1.8);
      break;
    }
    case HandPose::Relaxed:
    default: {
      for (int i = 0; i < count; i++) {
        double fy = spreadStart + i * spreadStep;
        finger(15, fy, 11.5 + (i == 1 ? 2.5 : 0), 4.6, 0.18 + i * 0.08);
      }
      finger(6, -10.5, 11.5, 4.9, -0.68);
      break;
    }
  }

  // Subtle palm crease line for readable cartoon anatomy
  inkLine(c, {8, -2}, {13, 5}, "rgba(120,82,70,0.45)", 1.7);
  c.restore();
}

// ================================================================== feet / shoes styles
void drawShoe(Canvas& c, vec2 ankle, double facingSign, ShoeStyle style, const std::string& shoeCol, const std::string& soleCol, const std::string& skin, const std::string& sockCol) {
  c.save();
  c.translate(ankle.x, ankle.y);
  c.scale(facingSign, 1.0);

  if (style == ShoeStyle::Barefoot) {
    c.beginPath();
    c.roundRect(-14, -4, 48, 22, 10);
    c.fillStyle(INK);
    c.fill();
    c.beginPath();
    c.roundRect(-10, -1, 40, 16, 8);
    c.fillStyle(skin);
    c.fill();
    for (int i = 0; i < 3; i++) inkLine(c, {22 + i * 4.5, 6}, {22 + i * 4.5, 13}, "rgba(120,82,70,0.5)", 1.6);
    c.restore();
    return;
  }

  if (style == ShoeStyle::Sandals) {
    // Foot base
    c.beginPath();
    c.roundRect(-14, -2, 48, 19, 9);
    c.fillStyle(INK);
    c.fill();
    c.beginPath();
    c.roundRect(-10, 1, 40, 13, 7);
    c.fillStyle(skin);
    c.fill();
    // Sole
    c.beginPath();
    c.roundRect(-16, 12, 54, 10, 4);
    c.fillStyle(INK);
    c.fill();
    c.beginPath();
    c.roundRect(-13, 14, 48, 6, 3);
    c.fillStyle(soleCol);
    c.fill();
    // Straps
    inkLine(c, {-4, 0}, {-2, 14}, shoeCol, 6.5);
    inkLine(c, {16, 1}, {20, 14}, shoeCol, 6.5);
    c.restore();
    return;
  }

  // Sock cuff peeking above shoe
  if (style == ShoeStyle::Sneakers || style == ShoeStyle::Loafers) {
    c.beginPath();
    c.roundRect(-11, -18, 22, 18, 4);
    c.fillStyle(INK);
    c.fill();
    c.beginPath();
    c.roundRect(-7.5, -15, 15, 14, 3);
    c.fillStyle(sockCol);
    c.fill();
  }

  if (style == ShoeStyle::Boots) {
    // Tall collar + lugged chunky sole
    c.beginPath();
    c.roundRect(-18, -28, 34, 42, 6);
    c.fillStyle(INK);
    c.fill();
    c.beginPath();
    c.roundRect(-20, -4, 60, 28, 11);
    c.fillStyle(INK);
    c.fill();
    // Upper leather
    c.beginPath();
    c.roundRect(-13, -24, 24, 34, 4);
    c.fillStyle(shoeCol);
    c.fill();
    c.beginPath();
    c.roundRect(-15, -1, 50, 20, 8);
    c.fillStyle(shoeCol);
    c.fill();
    // Lugged sole
    c.beginPath();
    c.roundRect(-18, 15, 56, 12, 4);
    c.fillStyle(INK);
    c.fill();
    c.beginPath();
    c.roundRect(-14, 17, 48, 7, 3);
    c.fillStyle(soleCol);
    c.fill();
    // Eyelets / laces
    for (int i = 0; i < 3; i++) inkLine(c, {4.0, -14.0 + i * 7.0}, {14.0, -14.0 + i * 7.0}, soleCol, 2.5);
    c.restore();
    return;
  }

  if (style == ShoeStyle::Loafers) {
    c.beginPath();
    c.roundRect(-18, -4, 58, 24, 10);
    c.fillStyle(INK);
    c.fill();
    c.beginPath();
    c.roundRect(-14, 0, 50, 16, 8);
    c.fillStyle(shoeCol);
    c.fill();
    // Low sole + heel notch
    c.beginPath();
    c.roundRect(-16, 14, 54, 8, 3);
    c.fillStyle(soleCol);
    c.fill();
    // Penny strap
    inkLine(c, {8, 2}, {22, 2}, "#221c20", 4.2);
    c.restore();
    return;
  }

  // Sneakers (default): chunky white sole, toe cap, diagonal stripe, laces
  c.beginPath();
  c.roundRect(-19, -8, 60, 31, 12);
  c.fillStyle(INK);
  c.fill();
  c.beginPath();
  c.roundRect(-14, -4, 50, 20, 9);
  c.fillStyle(shoeCol);
  c.fill();
  // White rubber sole
  c.beginPath();
  c.roundRect(-17, 13, 56, 10, 4);
  c.fillStyle(INK);
  c.fill();
  c.beginPath();
  c.roundRect(-14, 15, 50, 6, 3);
  c.fillStyle(soleCol);
  c.fill();
  // Toe cap & racing stripe
  filledEllipse(c, 31, 11, 9, 7, 0, soleCol);
  inkLine(c, {4, 12}, {16, 2}, soleCol, 4.0);
  inkLine(c, {8, -2}, {18, 2}, soleCol, 2.2);
  inkLine(c, {13, 1}, {22, 5}, soleCol, 2.2);
  c.restore();
}

// ================================================================== torso & shoulders
void drawTorsoAndShoulders(Canvas& c, const RigSpec& s, double neckY, double hipY, double yaw) {
  const double shW = s.shoulderW;
  const double wW = s.waistW;
  const double hW = s.hipW;
  const double shift = clamp(yaw, -1, 1) * 26.0;

  // Shoulder cap geometry varies by ShoulderStyle
  double capLift = s.shoulder == ShoulderStyle::Padded ? -12.0 : s.shoulder == ShoulderStyle::Square ? -6.0 : s.shoulder == ShoulderStyle::Sloped ? 10.0 : 0.0;
  double capOut = s.shoulder == ShoulderStyle::Padded ? 12.0 : s.shoulder == ShoulderStyle::Square ? 8.0 : 0.0;

  auto torsoPath = [&]() {
    c.beginPath();
    c.moveTo(-shW - capOut, neckY + 12 + capLift);
    c.quadraticCurveTo(0, neckY - 12, shW + capOut, neckY + 12 + capLift);
    c.lineTo(wW, (neckY + hipY) * 0.56);
    c.lineTo(hW, hipY + 14);
    c.quadraticCurveTo(0, hipY + 26, -hW, hipY + 14);
    c.lineTo(-wW, (neckY + hipY) * 0.56);
    c.closePath();
  };

  // Cut-out ink backing dragged slightly to shade side
  c.save();
  c.translate(5.5, 6.5);
  torsoPath();
  c.fillStyle(INK);
  c.fill();
  c.restore();

  // Outer ink border
  torsoPath();
  c.strokeStyle(INK);
  c.lineWidth(12.0);
  c.lineJoin("round");
  c.stroke();
  c.fillStyle(s.topCol);
  c.fill();

  // Clipped interior outfit details
  c.save();
  torsoPath();
  c.clip();

  // Cool blue shade band on the right edge (house style)
  Gradient g = c.createLinearGradient(-hW, 0, hW + 10, 0);
  g.addColorStop(0.0, "rgba(255,248,230,0.16)")
      .addColorStop(0.55, "rgba(255,248,230,0)")
      .addColorStop(0.75, "rgba(42,56,102,0.28)")
      .addColorStop(1.0, "rgba(28,38,74,0.48)");
  c.fillStyle(Paint(g));
  c.fillRect(-hW - 30, neckY - 30, (hW + 30) * 2, hipY - neckY + 80);

  // Waistband / hem
  if (s.upper == UpperStyle::Jacket || s.upper == UpperStyle::Hoodie || s.upper == UpperStyle::Cardigan) {
    c.fillStyle(s.topShade);
    c.fillRect(-hW - 20, hipY - 12, (hW + 20) * 2, 42);
    inkLine(c, {-hW - 10, hipY - 12}, {hW + 10, hipY - 12}, INK, 3.0);
  }

  switch (s.upper) {
    case UpperStyle::Jacket: {
      // Open tee triangle + zipper + collar flaps
      c.beginPath();
      c.moveTo(shift - 22, neckY - 16);
      c.lineTo(shift + 22, neckY - 16);
      c.lineTo(shift, neckY + 56);
      c.closePath();
      c.fillStyle(s.topAccent);
      c.fill();
      inkLine(c, {shift, neckY + 54}, {shift, hipY + 20}, INK, 5.0);
      inkLine(c, {shift + 5, neckY + 62}, {shift + 5, neckY + 76}, s.trimCol, 4.2);
      // Raglan shoulder seams
      inkLine(c, {shift - 26, neckY + 4}, {-shW, neckY + 58}, s.topShade, 2.6);
      inkLine(c, {shift + 26, neckY + 4}, {shW, neckY + 58}, s.topShade, 2.6);
      // Chest pocket
      inkLine(c, {shift + 20, neckY + 64}, {shift + 42, neckY + 60}, INK, 3.4);
      break;
    }
    case UpperStyle::Hoodie: {
      // Kangaroo pocket + drawstrings
      c.beginPath();
      c.roundRect(shift - 34, hipY - 58, 68, 38, 8);
      c.fillStyle(s.topShade);
      c.fill();
      c.strokeStyle(INK);
      c.lineWidth(3.0);
      c.stroke();
      inkLine(c, {shift - 12, neckY + 8}, {shift - 14, neckY + 52}, s.topAccent, 4.0);
      inkLine(c, {shift + 12, neckY + 8}, {shift + 14, neckY + 52}, s.topAccent, 4.0);
      break;
    }
    case UpperStyle::Striped: {
      for (double y = neckY + 32; y < hipY + 8; y += 26) {
        c.fillStyle(s.topShade);
        c.fillRect(-hW - 20, y, (hW + 20) * 2, 11);
      }
      break;
    }
    case UpperStyle::Coat: {
      inkLine(c, {shift + 6, neckY + 22}, {shift + 8, hipY + 26}, INK, 3.5);
      for (int i = 0; i < 3; i++) {
        filledCircle(c, shift - 12, neckY + 62 + i * 32, 4.5, s.trimCol, INK, 2.0);
        filledCircle(c, shift + 18, neckY + 62 + i * 32, 4.5, s.trimCol, INK, 2.0);
      }
      break;
    }
    case UpperStyle::Polo: {
      c.beginPath();
      c.roundRect(shift - 10, neckY + 2, 20, 44, 4);
      c.fillStyle(s.topAccent);
      c.fill();
      filledCircle(c, shift, neckY + 18, 3.5, INK);
      filledCircle(c, shift, neckY + 34, 3.5, INK);
      break;
    }
    case UpperStyle::Cardigan: {
      c.beginPath();
      c.moveTo(shift - 24, neckY - 12);
      c.lineTo(shift + 24, neckY - 12);
      c.lineTo(shift, neckY + 82);
      c.closePath();
      c.fillStyle(s.topAccent);
      c.fill();
      for (int i = 0; i < 3; i++) filledCircle(c, shift, neckY + 96 + i * 24, 4.8, s.trimCol, INK, 2.0);
      break;
    }
    case UpperStyle::Tee:
    default: {
      // Crisp collar arc
      c.beginPath();
      c.arc(shift, neckY + 2, 26, 0.15, PI - 0.15);
      c.strokeStyle(s.topAccent);
      c.lineWidth(7.0);
      c.stroke();
      break;
    }
  }
  c.restore();

  // Shoulder cap pads / seam accents drawn on top
  if (s.shoulder == ShoulderStyle::Padded) {
    for (double sx : {-1.0, 1.0}) {
      filledEllipse(c, sx * (shW + 2), neckY + 14, 18, 12, sx * 0.25, s.topShade, INK, 3.5);
    }
  }

  // Belt across waist/hip seam
  c.fillStyle(s.beltCol);
  c.fillRect(-hW + 2, hipY + 4, (hW - 2) * 2, 13);
  c.strokeStyle(INK);
  c.lineWidth(3.0);
  c.strokeRect(-hW + 2, hipY + 4, (hW - 2) * 2, 13);
  c.fillStyle("#e5be54");
  c.fillRect(shift - 10, hipY + 3, 20, 15);
  c.strokeRect(shift - 10, hipY + 3, 20, 15);
}

// ================================================================== head, hair & face
void drawHeadAndFace(Canvas& c, const RigSpec& s, vec2 headC, double yaw, double tilt,
                     const std::string& face, vec2 gaze, double blink, double browL, double browR,
                     const std::string& talk, double t, double sweat) {
  c.save();
  c.translate(headC.x, headC.y);
  c.rotate(rad(tilt));

  double rx = HEAD_R, ry = HEAD_R * 0.96;
  if (s.headShape == HeadShape::Oval) { rx *= 0.92; ry *= 1.08; }
  else if (s.headShape == HeadShape::Square) { rx *= 1.0; ry *= 0.98; }
  else if (s.headShape == HeadShape::Pear) { rx *= 1.02; ry *= 1.0; }

  auto headShapePath = [&]() {
    if (s.headShape == HeadShape::Square) {
      c.beginPath();
      c.roundRect(-rx, -ry, rx * 2, ry * 2, 34);
    } else if (s.headShape == HeadShape::Pear) {
      c.beginPath();
      c.moveTo(0, -ry);
      c.bezierCurveTo(rx * 0.85, -ry, rx * 0.95, 0, rx * 1.08, ry * 0.45);
      c.quadraticCurveTo(rx * 0.8, ry, 0, ry);
      c.quadraticCurveTo(-rx * 0.8, ry, -rx * 1.08, ry * 0.45);
      c.bezierCurveTo(-rx * 0.95, 0, -rx * 0.85, -ry, 0, -ry);
      c.closePath();
    } else {
      c.beginPath();
      c.ellipse(0, 0, rx, ry, 0, 0, 2 * PI);
    }
  };

  // Back hair layer (ponytail / bob)
  if (s.hair == HairStyle::Bob) {
    filledEllipse(c, -yaw * 10, 12, rx + 20, ry + 14, 0, INK);
    filledEllipse(c, -yaw * 10, 12, rx + 12, ry + 6, 0, s.hairDark);
  } else if (s.hair == HairStyle::Ponytail) {
    double px = -yaw * 20 + (yaw >= 0 ? -rx - 18 : rx + 18);
    filledEllipse(c, px, -10, 32, 48, yaw >= 0 ? -0.35 : 0.35, INK);
    filledEllipse(c, px, -10, 25, 40, yaw >= 0 ? -0.35 : 0.35, s.hairCol);
  }

  // Ears
  for (double sx : {-1.0, 1.0}) {
    filledEllipse(c, sx * (rx + 2), 6, 16, 20, 0, INK);
    filledEllipse(c, sx * (rx + 2), 6, 10, 14, 0, s.skin);
  }

  // Cut-out ink backing dragged toward shade side
  c.save();
  c.translate(6.0, 7.0);
  headShapePath();
  c.fillStyle(INK);
  c.fill();
  c.restore();

  // Main head fill + outline
  headShapePath();
  c.strokeStyle(INK);
  c.lineWidth(12.0);
  c.stroke();
  c.fillStyle(s.skin);
  c.fill();

  // Cool blue rim shade on right edge
  c.save();
  headShapePath();
  c.clip();
  Gradient g = c.createRadialGradient(-34, -30, 56, -34, -30, 150);
  g.addColorStop(0.0, "rgba(180,192,235,0)")
      .addColorStop(0.65, "rgba(165,180,228,0.18)")
      .addColorStop(1.0, "rgba(130,148,210,0.48)");
  c.fillStyle(Paint(g));
  c.fillRect(-rx - 20, -ry - 20, (rx + 20) * 2, (ry + 20) * 2);
  c.restore();

  // Front hair styles
  if (s.hair != HairStyle::Bald) {
    double fx = yaw * 14.0;
    if (s.hair == HairStyle::Quiff) {
      filledEllipse(c, fx + 4, -ry + 12, rx * 0.98, 44, -0.08, INK);
      filledEllipse(c, fx + 12, -ry - 8, 56, 36, -0.25, INK);
      filledEllipse(c, fx + 4, -ry + 12, rx * 0.92, 37, -0.08, s.hairCol);
      filledEllipse(c, fx + 12, -ry - 8, 49, 29, -0.25, s.hairCol);
      filledEllipse(c, fx - 4, -ry - 14, 28, 12, -0.22, s.hairHi);
    } else if (s.hair == HairStyle::Spiky) {
      for (int i = -2; i <= 2; i++) {
        c.beginPath();
        c.moveTo(fx + i * 28 - 22, -ry + 26);
        c.lineTo(fx + i * 32, -ry - 28 - (i == 0 ? 14 : 0));
        c.lineTo(fx + i * 28 + 22, -ry + 26);
        c.closePath();
        c.strokeStyle(INK);
        c.lineWidth(9);
        c.stroke();
        c.fillStyle(s.hairCol);
        c.fill();
      }
    } else if (s.hair == HairStyle::Curls) {
      for (int i = -3; i <= 3; i++) {
        double cx = fx + i * 26;
        double cy = -ry + 16 + std::fabs(i) * 5;
        filledCircle(c, cx, cy, 26, INK);
        filledCircle(c, cx, cy, 20, s.hairCol);
      }
    } else if (s.hair == HairStyle::Buzz) {
      filledEllipse(c, fx, -ry + 22, rx * 0.92, 32, 0, s.hairDark);
    } else {  // Bob / Ponytail fringe
      c.beginPath();
      c.roundRect(-rx - 2, -ry - 8, rx * 2 + 4, 62, 26);
      c.fillStyle(INK);
      c.fill();
      c.beginPath();
      c.roundRect(-rx + 5, -ry - 2, rx * 2 - 10, 50, 22);
      c.fillStyle(s.hairCol);
      c.fill();
    }
  }

  // Facial features shifted by head yaw
  const double shiftX = yaw * 34.0;
  const double ex = 32.0;
  const double ey = 4.0;

  // Blush cheeks
  filledEllipse(c, shiftX - 46, ey + 24, 15, 8, 0, "rgba(242,148,136,0.45)");
  filledEllipse(c, shiftX + 46, ey + 24, 15, 8, 0, "rgba(242,148,136,0.45)");

  // Eyes
  const bool wide = (face == "shock" || face == "panic" || face == "spot");
  const bool squint = (face == "smug" || face == "suspicious" || face == "wince");
  for (int i = 0; i < 2; i++) {
    double sgn = i == 0 ? -1.0 : 1.0;
    double cx = shiftX + sgn * ex;
    bool closed = (blink > 0.5) || (face == "wink" && i == 1);
    if (closed) {
      inkLine(c, {cx - 13, ey}, {cx + 13, ey + 2}, INK, 5.2);
    } else if (squint && face == "wince") {
      inkLine(c, {cx - 11, ey - 5}, {cx + 8, ey + 1}, INK, 4.8);
      inkLine(c, {cx + 8, ey + 1}, {cx - 11, ey + 7}, INK, 4.8);
    } else {
      double ery = wide ? 17.0 : squint ? 8.5 : 13.5;
      filledEllipse(c, cx, ey, 12.5, ery, 0, "#ffffff", INK, 4.0);
      double px = cx + clamp(gaze.x, -1, 1) * 5.0;
      double py = ey + clamp(gaze.y, -1, 1) * 4.5;
      filledCircle(c, px, py, wide ? 4.8 : 5.6, INK);
      filledCircle(c, px - 2.0, py - 2.0, 2.0, "#ffffff");
    }
  }

  // Brows
  double bl = browL, br = browR;
  if (face == "shock" || face == "panic") { bl += 12; br += 12; }
  else if (face == "suspicious") { br += 14; bl -= 6; }
  else if (face == "angry") { bl -= 6; br -= 6; }
  inkLine(c, {shiftX - ex - 16, ey - 24 - bl}, {shiftX - ex + 14, ey - 26 - bl + (face == "angry" ? 9 : 0)}, INK, 6.2);
  inkLine(c, {shiftX + ex - 14, ey - 26 - br + (face == "angry" ? 9 : 0)}, {shiftX + ex + 16, ey - 24 - br}, INK, 6.2);

  // Eyewear
  if (s.eyewear == Eyewear::RoundGlasses) {
    for (double sx : {-1.0, 1.0}) filledCircle(c, shiftX + sx * ex, ey, 22, "rgba(255,255,255,0.12)", s.eyewearCol, 4.6);
    inkLine(c, {shiftX - 10, ey}, {shiftX + 10, ey}, s.eyewearCol, 4.0);
  } else if (s.eyewear == Eyewear::SquareGlasses) {
    for (double sx : {-1.0, 1.0}) {
      c.beginPath();
      c.roundRect(shiftX + sx * ex - 22, ey - 16, 44, 32, 6);
      c.strokeStyle(s.eyewearCol);
      c.lineWidth(4.8);
      c.stroke();
    }
    inkLine(c, {shiftX - 10, ey - 2}, {shiftX + 10, ey - 2}, s.eyewearCol, 4.0);
  } else if (s.eyewear == Eyewear::Shades) {
    for (double sx : {-1.0, 1.0}) {
      c.beginPath();
      c.roundRect(shiftX + sx * ex - 25, ey - 15, 50, 30, 8);
      c.fillStyle("#1a1e2a");
      c.fill();
      c.strokeStyle(INK);
      c.lineWidth(4.0);
      c.stroke();
      inkLine(c, {shiftX + sx * ex - 14, ey - 6}, {shiftX + sx * ex - 2, ey + 6}, "rgba(255,255,255,0.45)", 3.2);
    }
    inkLine(c, {shiftX - 8, ey - 6}, {shiftX + 8, ey - 6}, INK, 4.5);
  }

  // Facial hair
  if (s.facialHair == FacialHair::Moustache) {
    filledEllipse(c, shiftX - 16, ey + 34, 20, 8, -0.25, s.hairCol, INK, 3.0);
    filledEllipse(c, shiftX + 16, ey + 34, 20, 8, 0.25, s.hairCol, INK, 3.0);
  } else if (s.facialHair == FacialHair::Beard) {
    c.beginPath();
    c.arc(shiftX, ey + 28, 48, 0.1, PI - 0.1);
    c.fillStyle(s.hairCol);
    c.fill();
    c.strokeStyle(INK);
    c.lineWidth(4.0);
    c.stroke();
  }

  // Mouth (modulated by talk cadence)
  double my = ey + 44.0;
  double talkOpen = (!talk.empty() && talk != "off") ? (0.4 + 0.6 * std::fabs(std::sin(t * 15.0))) : 0.0;
  if (talkOpen > 0.45 || face == "shock" || face == "panic") {
    double mw = face == "shock" ? 18.0 : 22.0;
    double mh = face == "shock" ? 20.0 : 12.0 + talkOpen * 10.0;
    filledEllipse(c, shiftX, my, mw, mh, 0, "#5e1e26", INK, 4.2);
  } else if (face == "grin" || face == "happy") {
    c.beginPath();
    c.arc(shiftX, my - 8, 22, 0.2, PI - 0.2);
    c.fillStyle("#ffffff");
    c.fill();
    c.strokeStyle(INK);
    c.lineWidth(4.5);
    c.stroke();
  } else if (face == "smug" || face == "wink" || face == "content") {
    c.beginPath();
    c.moveTo(shiftX - 18, my - 2);
    c.quadraticCurveTo(shiftX + 2, my + 12, shiftX + 22, my - 8);
    c.strokeStyle(INK);
    c.lineWidth(5.0);
    c.lineCap("round");
    c.stroke();
  } else if (face == "nervous" || face == "sad" || face == "wince") {
    c.beginPath();
    c.moveTo(shiftX - 18, my + 6);
    c.quadraticCurveTo(shiftX, my - 10, shiftX + 18, my + 6);
    c.strokeStyle(INK);
    c.lineWidth(4.8);
    c.lineCap("round");
    c.stroke();
  } else {
    inkLine(c, {shiftX - 16, my}, {shiftX + 16, my}, INK, 4.8);
  }

  // Sweat drop
  if (sweat > 0.1) {
    double sy = -24 + std::fmod(t * 28.0, 26.0);
    filledEllipse(c, rx - 18, sy, 8 * sweat, 13 * sweat, 0.18, "#8fd6ff", INK, 2.8);
  }

  c.restore();
}

// ================================================================== presets
}  // namespace

RigSpec presetMaxRig() {
  RigSpec r;
  r.name = "max_rig";
  r.hair = HairStyle::Quiff;
  r.eyewear = Eyewear::RoundGlasses;
  r.upper = UpperStyle::Jacket;
  r.shoulder = ShoulderStyle::Rounded;
  r.sleeve = SleeveStyle::Long;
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
  r.shoulderW = 70.0;
  r.waistW = 76.0;
  r.hipW = 78.0;
  r.headShape = HeadShape::Pear;
  r.hair = HairStyle::Buzz;
  r.hairCol = "#dcd8de";
  r.hairDark = "#a49dab";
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
  r.shoulderW = 72.0;
  r.waistW = 62.0;
  r.hipW = 68.0;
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
      auto smat = surf("#2a3552", {.rough = 1.0, .ink = 0.0, .opacity = 0.34, .blend = Blend::Alpha, .depthWrite = false});
      shadow = mesh(circleGeo(0.32, 24), smat, {0, 0.004, 0}, quat::axis({1, 0, 0}, -PI / 2));
      shadow->cast = false;
      shadow->receive = false;
      shadow->scl = {1.15, 0.62, 1.0};
      pivot->add(shadow);
    }
  }

  void drawFrame(double t, const vec3& camPos, const vec3& worldPos) {
    Canvas& c = tex->c;
    c.clear();
    c.save();

    // Scale figure coordinates into the 768x1024 card (ground at y = 955 px)
    const double pxPerUnit = (cardH / opt.texH) > 0 ? (opt.texH * FIG_UNIT / cardH) * spec.scale : 1.0;
    const double cx = opt.texW * 0.5;
    const double footY = opt.texH * (1.0 - 0.14 / cardH);  // exact ground line y = 0 in world

    // Evaluate keys at time t
    std::string face = "content", talk;
    vec2 gaze{0, 0};
    double yaw = 0, lean = 0, tilt = 0, pop = 0, squat = 0, browL = 0, browR = 0, sweat = 0;
    HandPose hPoseL = spec.defaultHandL, hPoseR = spec.defaultHandR;
    std::optional<vec2> hTargetL, hTargetR;
    vec3 at = opt.at;
    double walkPhase = 0, walkAmt = 0;
    double blink = 0;

    for (const auto& k : keys) {
      if (t < k.t) break;
      double u = k.dur > 0 ? ease(clamp((t - k.t) / k.dur), k.ease) : 1.0;
      if (!k.face.empty()) face = k.face;
      if (k.gaze) gaze = gaze + (*k.gaze - gaze) * u;
      if (k.yaw) yaw = lerp(yaw, *k.yaw, u);
      if (k.lean) lean = lerp(lean, *k.lean, u);
      if (k.tilt) tilt = lerp(tilt, *k.tilt, u);
      if (k.pop) pop = *k.pop * std::exp(-7.0 * std::max(0.0, t - k.t)) * std::sin(18.0 * std::max(0.0, t - k.t));
      if (k.squat) squat = lerp(squat, *k.squat, u);
      if (k.browL) browL = lerp(browL, *k.browL, u);
      if (k.browR) browR = lerp(browR, *k.browR, u);
      if (k.sweat) sweat = lerp(sweat, *k.sweat, u);
      if (k.handPoseL) hPoseL = *k.handPoseL;
      if (k.handPoseR) hPoseR = *k.handPoseR;
      if (k.handL) hTargetL = hTargetL ? (*hTargetL + (*k.handL - *hTargetL) * u) : *k.handL;
      if (k.handR) hTargetR = hTargetR ? (*hTargetR + (*k.handR - *hTargetR) * u) : *k.handR;
      if (!k.talk.empty()) talk = (k.talk == "off") ? "" : k.talk;
      if (k.at) {
        double wu = k.dur > 0 ? clamp((t - k.t) / k.dur) : 1.0;
        at = mix(at, *k.at, wu);
        if (k.walk && wu > 0 && wu < 1) {
          walkAmt = 1.0;
          walkPhase = t * 8.0 * k.stride;
        }
      }
    }
    for (double bt : blinks) {
      double d = t - bt;
      if (d >= 0 && d < 0.11) blink = 1.0;
    }

    // Subtle idle breathing
    double breath = std::sin(t * 2.8) * 2.6;
    c.translate(cx, footY);
    c.scale(pxPerUnit, pxPerUnit);

    const double ankleY = -22.0;
    const double hipY = ankleY - spec.legLen * (1.0 - 0.18 * squat);
    const double neckY = hipY - spec.torsoH + breath - pop * 18.0;
    const vec2 headC{std::sin(rad(lean)) * 18.0, neckY - HEAD_R * 0.96};

    // -------------------------------------------------------------- lower body & legs
    const double hipOffX = spec.hipW * 0.48;
    const double strideX = walkAmt * std::sin(walkPhase) * 48.0;
    const double liftL = walkAmt * std::max(0.0, std::cos(walkPhase)) * 22.0;
    const double liftR = walkAmt * std::max(0.0, -std::cos(walkPhase)) * 22.0;

    // Slight outward stance so feet never cross or touch
    vec2 hipL{-hipOffX, hipY + 10}, hipR{hipOffX, hipY + 10};
    vec2 ankL{-hipOffX - 10 + strideX, ankleY - liftL};
    vec2 ankR{hipOffX + 10 - strideX, ankleY - liftR};

    double segL = std::max(spec.legLen * 0.502, length(ankL - hipL) * 0.502);
    double segR = std::max(spec.legLen * 0.502, length(ankR - hipR) * 0.502);
    // In canvas y-down space, hip->ankle is ~+PI/2: +1 bends LEFT (outward for legL), -1 bends RIGHT (outward for legR)
    vec2 kneeL = solveIK(hipL, ankL, segL, segL, 1);
    vec2 kneeR = solveIK(hipR, ankR, segR, segR, -1);

    auto drawLeg = [&](vec2 hip, vec2 knee, vec2 ank, double facingSign) {
      if (spec.lower == LowerStyle::Shorts || spec.lower == LowerStyle::Skirt) {
        // Bare lower legs (skin) + shorts/skirt upper leg
        drawCapsule(c, knee, ank, 11.5, 9.5, spec.skin, "rgba(170,150,145,0.25)", 7.5);
        if (spec.lower == LowerStyle::Shorts) {
          drawCapsule(c, hip, knee, 22.0, 20.0, spec.lowerCol, spec.lowerShade, 8.0);
        } else {
          drawCapsule(c, hip, knee, 13.0, 11.5, spec.skin, "rgba(170,150,145,0.25)", 7.5);
        }
      } else {
        double wTop = spec.lower == LowerStyle::Cargo ? 24.0 : spec.lower == LowerStyle::Joggers ? 21.0 : 19.5;
        double wBot = spec.lower == LowerStyle::Joggers ? 12.5 : spec.lower == LowerStyle::Cargo ? 20.0 : 16.5;
        drawCapsule(c, hip, knee, wTop, (wTop + wBot) * 0.5, spec.lowerCol, spec.lowerShade, 8.5);
        drawCapsule(c, knee, ank, (wTop + wBot) * 0.5, wBot, spec.lowerCol, spec.lowerShade, 8.5);
        if (spec.lower == LowerStyle::Cargo) {
          // Side cargo flap pocket
          c.fillStyle(spec.lowerShade);
          c.fillRect(knee.x - 12, (hip.y + knee.y) * 0.5, 24, 28);
          c.strokeStyle(INK);
          c.lineWidth(3.0);
          c.strokeRect(knee.x - 12, (hip.y + knee.y) * 0.5, 24, 28);
        }
        if (spec.lower == LowerStyle::Joggers) {
          inkLine(c, {ank.x - 13, ank.y - 6}, {ank.x + 13, ank.y - 6}, spec.lowerShade, 7.0);
        }
      }
      drawShoe(c, ank, facingSign, spec.shoes, spec.shoeCol, spec.soleCol, spec.skin, spec.sockCol);
    };

    drawLeg(hipL, kneeL, ankL, -1.0);
    drawLeg(hipR, kneeR, ankR, 1.0);

    // Skirt pleated A-line over upper legs
    if (spec.lower == LowerStyle::Skirt) {
      c.beginPath();
      c.moveTo(-spec.hipW + 2, hipY + 8);
      c.lineTo(spec.hipW - 2, hipY + 8);
      c.lineTo(spec.hipW + 34, hipY + spec.legLen * 0.56);
      c.quadraticCurveTo(0, hipY + spec.legLen * 0.62, -spec.hipW - 34, hipY + spec.legLen * 0.56);
      c.closePath();
      c.strokeStyle(INK);
      c.lineWidth(11.0);
      c.lineJoin("round");
      c.stroke();
      c.fillStyle(spec.lowerCol);
      c.fill();
      for (int i = -2; i <= 2; i++) inkLine(c, {i * 20.0, hipY + 14}, {i * 29.0, hipY + spec.legLen * 0.54}, spec.lowerShade, 3.0);
    }

    // -------------------------------------------------------------- torso + shoulders
    c.save();
    c.translate(0, hipY);
    c.rotate(rad(lean));
    c.translate(0, -hipY);

    drawTorsoAndShoulders(c, spec, neckY, hipY, yaw);

    // -------------------------------------------------------------- arms + sleeves + hands
    vec2 shL{-spec.shoulderW, neckY + 26};
    vec2 shR{spec.shoulderW, neckY + 26};
    double swing = walkAmt * std::sin(walkPhase) * 38.0;
    vec2 defaultHL{-spec.shoulderW - 42, hipY + 16 - swing};
    vec2 defaultHR{spec.shoulderW + 42, hipY + 16 + swing};
    vec2 targetL = hTargetL ? (vec2{0, neckY} + *hTargetL) : defaultHL;
    vec2 targetR = hTargetR ? (vec2{0, neckY} + *hTargetR) : defaultHR;

    auto drawArm = [&](vec2 sh, vec2 wr, double sideSign, HandPose hp) {
      // 1. Smooth curvy black ink arm along the full quadratic Bezier (same house feel as kit::Actor)
      BowCurve curve = sampleBowArm(sh, wr, sideSign, spec.armLen, 16);
      drawCurvedStrip(c, curve.pts, 6.2, 5.4, INK, "", 0.0);

      // 2. Cover the upper portion (or full arm) in the sleeve garment along the exact same spline
      if (spec.sleeve != SleeveStyle::Sleeveless) {
        double frac = spec.sleeve == SleeveStyle::Long ? 1.0 : spec.sleeve == SleeveStyle::Rolled ? 0.56 : 0.36;
        int endIdx = std::max(2, (int)std::lround(frac * (curve.pts.size() - 1)));
        std::vector<vec2> sleevePts(curve.pts.begin(), curve.pts.begin() + endIdx + 1);
        double wEnd = spec.sleeve == SleeveStyle::Long ? 11.4 : 13.8;
        drawCurvedStrip(c, sleevePts, 14.8, wEnd, spec.topCol, spec.topShade, 7.2);

        vec2 endPt = sleevePts.back();
        vec2 tan = endPt - sleevePts[sleevePts.size() - 2];
        double cuffAng = std::atan2(tan.y, tan.x) + PI / 2.0;
        if (spec.sleeve == SleeveStyle::Rolled) {
          filledEllipse(c, endPt.x, endPt.y, 16.5, 9.0, cuffAng, spec.topAccent, INK, 3.6);
        } else if (spec.sleeve == SleeveStyle::Short) {
          filledEllipse(c, endPt.x, endPt.y, 16.2, 7.0, cuffAng, spec.topShade, INK, 3.2);
        }
      }

      double handAng = std::atan2(curve.endTangent.y, curve.endTangent.x);
      drawHand(c, wr, handAng, sideSign, spec.handStyle, hp, spec.skin);
    };

    drawArm(shL, targetL, -1.0, hPoseL);
    drawArm(shR, targetR, 1.0, hPoseR);

    // -------------------------------------------------------------- head & face
    drawHeadAndFace(c, spec, headC, yaw, tilt, face, gaze, blink, browL, browR, talk, t, sweat);

    c.restore();
    c.restore();

    tex->dirty = true;
    (void)camPos;
    (void)worldPos;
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
  // Update billboard rotation toward camera (same slight angle feel as kit::Actor)
  vec3 p = node->pos;
  vec3 to = w.cam.pos - p;
  double d = std::remainder(std::atan2(to.x, to.z) - impl->opt.base, 2 * PI);
  double off = clamp(d * (1.0 - impl->opt.turn), -0.2, 0.2);
  impl->pivot->rot = quat::axis({0, 1, 0}, impl->opt.base + d - off);

  impl->drawFrame(t, w.cam.pos, p);
}

}  // namespace studio::rig
