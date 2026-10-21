#include "astro_instance.hpp"
#include "engine/core/debug.hpp"

using namespace Engine;

namespace Game {

AstroInstance::AstroInstance(const AstroData &data)
    : data(data) {}
AstroInstance::~AstroInstance() {
#if DEBUG_MODE
    Engine::debug.info("[%s] type=%s; name=%s", __FUNCTION__, nameAstroType[data.type], data.name.c_str());
#endif
}
const Engine::mat4 &AstroInstance::GetModelTransform() const {
    return modelTransform;
}
void AstroInstance::ComputeModelTransform() {
    modelTransform = glm::translate(position) * glm::rotate(rotation, upAxis);
}

void AstroInstance::Generate() {
    debug.info("Generating Astro TYPE:%s", nameAstroType[data.type]);

    SetShaderProgram();
    SetMeshBuffer();
    GenerateTexture();
}
void AstroInstance::Draw() const {
}
void AstroInstance::GenerateTexture() {
}
void AstroInstance::SetShaderProgram() {
}
void AstroInstance::SetMeshBuffer() {
}

} // namespace Game