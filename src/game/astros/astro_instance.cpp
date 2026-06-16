#include "astro_instance.hpp"

namespace TP {

AstroInstance::AstroInstance(const AstroData &data) : data(data) {}

mat4 AstroInstance::GetTransform() const {
  return MatrixMultiply(mat4::rot(upAxis, rotation),
                        MatrixTranslate(position.x, position.y, position.z));
}
} // namespace TP