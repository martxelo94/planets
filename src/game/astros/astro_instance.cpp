#include "astro_instance.hpp"

namespace Game {

AstroInstance::AstroInstance(const AstroData &data)
    : data(data) {}

const Engine::mat4 &AstroInstance::GetModelTransform() const {
    return modelTransform;
}
void AstroInstance::ComputeModelTransform() {
    modelTransform = glm::translate(position) * glm::rotate(rotation, upAxis);
}
} // namespace Game