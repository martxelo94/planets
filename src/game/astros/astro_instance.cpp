#include "astro_instance.hpp"
#include "engine/core/debug.hpp"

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
} // namespace Game