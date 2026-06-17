#ifndef RAY_3D_HPP
#define RAY_3D_HPP

#include "types.hpp"

namespace Engine::Math {
struct Ray3D {
  vec3 position;
  vec3 direction;
};
} // namespace Engine::Math

#endif