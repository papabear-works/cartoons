# Prefab 2.5D Environments (`studio::env`)

Modular outdoor mountain-valley towns, suburban houses, greenery, and furnished indoor room prefabs built outside `engine/` with pure `rk` scene primitives and `bake()`.

## Usage

1. Add a sibling `<film>_env.cpp` next to `<film>.cpp`:
   ```cpp
   #include "../../environments/town_env.cpp"
   ```
2. Include the header in `<film>.cpp`:
   ```cpp
   #include "../../environments/town_env.h"
   using namespace studio::env;

   // Full outdoor valley subdivision with mountains, pines, shrubs & 10 varied houses:
   w->add(subdivision({.fromX = -46, .toX = 46, .includeMountains = true, .includeGreenery = true}));

   // Or a furnished indoor room with practical Lamp pools & mountain window view:
   w->add(indoorRoom(w.get(), {.style = RoomStyle::LivingRoom, .windowView = true}));
   ```

## Available Prefabs

| Prefab | Styles / Options | Details |
|---|---|---|
| `subdivision()` | Full suburban Main Street + valley | Asphalt road, crosswalks, kerbed sidewalks, streetlamps, benches, hydrants, mailboxes, 10 houses across both sides, pine forest & mountains |
| `housePrefab()` | `Cottage`, `Craftsman`, `Townhouse`, `ModernVilla`, `ShopCafe`, `GarageHome` | Cutout window/door reveals, flower boxes, porch lanterns, pitched/modern roofs, driveways, picket fences |
| `mountainRange()` | Multi-ridge terrain | `Pat::Rock` granite cliffs, snow-capped upper ridges & rolling `Pat::Grass` foothills |
| `pineTree()` / `shrubCluster()` | Evergreen pines & flowering hedges | Layered irregular needle cones + dense flowering bush clusters |
| `indoorRoom()` | `LivingRoom`, `Kitchen`, `Bedroom`, `KidsNursery` | Plank floors, area rugs, wainscoting, moldings, framed art, practical ceiling/lamp point lights & scenic mountain window view |

Showcase film: [../films/town_tour/town_tour.cpp](../films/town_tour/town_tour.cpp)
