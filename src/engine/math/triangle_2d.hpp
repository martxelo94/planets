#ifndef TRIANGLE_2D_HPP
#define TRIANGLE_2D_HPP

#include <array>
#include "types.hpp"

namespace Engine::Math {
struct Triangle2D {
  union {
    struct {

      vec2 a, b, c;
    };
    std::array<vec2, 3> p;
  };
  void BarycentricCoordinates(const vec2 &point, float *u, float *v,
                              float *w) const;
  void BarycentricCoordinates(const vec2 &point, vec3 *v) const;
  vec3 BarycentricCoordinates(const vec2 &point) const;

  bool IsPointInside(const vec2& point) const;
  float Area() const;
  float Determinant() const;
  int IsClockwise() const;
  int IsCounterClockwise()const;
  int IsDegenerate() const;
  void SortTriangleCCW();
};
} // namespace Engine::Math

#endif