#include "astro_instance.hpp"

namespace Game {

AstroInstance::AstroInstance(const AstroData &data)
    : data(data) {}

Engine::mat4 AstroInstance::GetTransform() const {
    return glm::translate(position) * glm::rotate(rotation, upAxis);
}
} // namespace Game