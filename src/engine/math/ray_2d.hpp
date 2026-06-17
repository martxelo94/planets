#ifndef RAY_2D_HPP
#define RAY_2D_HPP

#include "types.hpp"

namespace Engine::Math {
struct Ray2D {
  vec2 origin;
  vec2 direction;

  bool Intersection(const Ray2D &other,
                    vec2 *intersectionPoint = nullptr) const;
  bool IsAtLeftSide(const vec2 &point) const;

  float DistanceSqr(const vec2 &point) const;
  float Distance(const vec2 &point) const;
};
} // namespace Engine::Math

#endif