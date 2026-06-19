#ifndef TRIANGLE_2D_HPP
#define TRIANGLE_2D_HPP

#include "types.hpp"
#include <array>

namespace Engine::Math {
struct Triangle2D {
  // ANONYMOUS UNIONS NOT SUPPORTED!
  // union {
  //   struct {
  //     vec2 a = {}, b = {}, c = {};
  //     };
  //     std::array<vec2, 3> p;
  // };
  vec2 a = {}, b = {}, c = {};

  Triangle2D() = default;
  Triangle2D(const Triangle2D &) = default;
  Triangle2D(const vec2 &a, const vec2 &b, const vec2 &c);
  Triangle2D(const std::array<vec2, 3> &p);

  void BarycentricCoordinates(const vec2 &point, float *u, float *v,
                              float *w) const;
  void BarycentricCoordinates(const vec2 &point, vec3 *v) const;
  vec3 BarycentricCoordinates(const vec2 &point) const;

  bool IsPointInside(const vec2 &point) const;
  float Area() const;
  float Determinant() const;
  int IsClockwise() const;
  int IsCounterClockwise() const;
  int IsDegenerate() const;
  void SortPointsCCW();
};
} // namespace Engine::Math

#endif