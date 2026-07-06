#include "untiled_astro_instance.hpp"
#include "assets/asset_library.hpp"
#include "engine/graphics/color.hpp"
#include "engine/graphics/primitive.hpp"
#include "game/astros/astro_instance.hpp"

namespace Game {

void UntiledAstroInstance::Generate() {
    // mesh = *assets.GetMesh(MESH_SPHERE_LOW_RES);
    // material = *assets.GetMaterial(MATERIAL_DEFAULT);
}

void UntiledAstroInstance::Draw() const {
    float scale = data.radius * size;
    mat4 transform =
        AstroInstance::GetTransform() * glm::scale(vec3_ones * scale);
    // DrawMesh(mesh, material, transform);
    Color32 c = data.type == AstroType::STAR        ? Color32::white
                : data.type == AstroType::GAS_GIANT ? Color32::red
                                                    : Color32::green;
    primitive.DrawSphere(position, scale, c);
    // if (data.type == AstroType::STAR)
    //   DrawSphereWires(position, scale, 12, 20, BLACK);
}
mat4 UntiledAstroInstance::GetTransform() const {
    return AstroInstance::GetTransform() * glm::scale(vec3_ones * data.radius * size);
}
} // namespace Game
