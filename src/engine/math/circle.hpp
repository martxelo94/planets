#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include "types.hpp"

namespace Engine::Math {

struct Circle {
  vec2 center;
  float radius2; // squared radius

  bool IsPointInside(const vec2 &point) const;
  static Circle Circumcircle(const vec2 &a, const vec2 &b,
                             const vec2 &c);
};
} // namespace Engine::Math

#endif