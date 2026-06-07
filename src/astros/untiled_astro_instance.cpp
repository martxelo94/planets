#include "untiled_astro_instance.hpp"
#include "../assets/asset_library.hpp"
#include <raylib.h>
#include <raymath.h>

namespace TP {

void UntiledAstroInstance::Generate() {
  mesh = *assets.GetMesh(MESH_SPHERE_LOW_RES);
  material = *assets.GetMaterial(MATERIAL_DEFAULT);
}

void UntiledAstroInstance::Draw() const {
  float scale = data.radius * size;
  Matrix transform =
      MatrixMultiply(MatrixScale(scale, scale, scale), GetTransform());
  // DrawMesh(mesh, material, transform);
  Color c = data.type == AstroType::STAR        ? WHITE
            : data.type == AstroType::GAS_GIANT ? ORANGE
                                                : GREEN;
  DrawSphere(position, scale, c);
  // if (data.type == AstroType::STAR)
  //   DrawSphereWires(position, scale, 12, 20, BLACK);
}
} // namespace TP
