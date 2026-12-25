#pragma once
// Modular 2.5D realistic outdoor town/subdivision & indoor room environment prefabs (outside engine/).
// Built purely with rk scene primitives, patterns (Grass/Brick/Siding/Planks/Rock), cutouts, and bake().

#include "kit.h"

namespace studio::env {
using namespace rk;

enum class HouseStyle { Cottage, Craftsman, Townhouse, ModernVilla, ShopCafe, GarageHome };
enum class RoomStyle { LivingRoom, Kitchen, Bedroom, KidsNursery };

struct HouseOpt {
  HouseStyle style = HouseStyle::Cottage;
  double w = 8.4;
  double d = 7.4;
  double wallH = 3.2;         // per floor
  int floors = 2;             // 1 or 2
  std::string bodyCol = "#ebe2ce";
  std::string trimCol = "#f6f1e4";
  std::string roofCol = "#9c4134";
  std::string accentCol = "#3d6a54";
  bool driveway = true;
  bool fence = true;
  double seed = 1.0;
};

struct MountainOpt {
  double centerZ = -48.0;     // depth behind town backdrop
  double width = 260.0;
  double maxH = 36.0;
  std::string rockCol = "#6b7386";
  std::string grassCol = "#4f7a38";
  std::string snowCol = "#f4f7fc";
  double seed = 7.0;
};

struct SubdivisionOpt {
  double fromX = -46.0;
  double toX = 46.0;
  double roadW = 9.0;         // paved asphalt width along z=0
  double walkW = 2.6;         // sidewalk width each side
  bool includeMountains = true;
  bool includeGreenery = true;
  int seed = 12;
};

struct RoomOpt {
  RoomStyle style = RoomStyle::LivingRoom;
  double w = 7.4;
  double d = 6.4;
  double h = 3.3;
  std::string wallCol = "#eae2d2";
  std::string trimCol = "#f7f3ea";
  std::string floorCol = "#9c7048";
  std::string accentCol = "#3a6b6e";
  bool windowView = true;     // real cut-out window showing mountains & pines outside
  double seed = 3.0;
};

/** Multi-ridge sculpted mountain range + foothills + snow peaks (baked). */
N mountainRange(const MountainOpt& o = {});

/** Layered evergreen pine tree with textured needles (baked). */
N pineTree(vec3 at, double h = 6.5, double seed = 1.0);

/** Dense hedge shrub & wildflower greenery cluster (baked). */
N shrubCluster(vec3 at, double s = 1.0, double seed = 1.0, bool flowers = true);

/** Detailed 3D suburban/town house prefab sitting at ground y=0, front facing +z. */
N housePrefab(vec3 at, double turn = 0.0, const HouseOpt& o = {});

/** PapaBear's Town mountain-valley suburban set: road, sidewalks, fences, 10 varied houses, lawns, trees & mountain scenery. */
N subdivision(const SubdivisionOpt& o = {});

/** Cozy furnished indoor room prefab centered at x=0, floor top at y=0, open toward +z camera side.
 *  Adds practical interior Lamp pools directly into w.lamps when passed. */
N indoorRoom(World* w, const RoomOpt& o = {});

}  // namespace studio::env
