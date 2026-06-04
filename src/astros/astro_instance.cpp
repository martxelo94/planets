#include "astro_instance.hpp"
#include <raymath.h>

namespace TP {

AstroInstance::AstroInstance(const AstroData &data) : data(data) {}

Matrix AstroInstance::GetTransform() const {
  return MatrixMultiply(MatrixRotate(upAxis, rotation),
                        MatrixTranslate(position.x, position.y, position.z));
}
} // namespace TP