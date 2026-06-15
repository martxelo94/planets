#ifndef LINE_SEGMENT_2D_HPP
#define LINE_SEGMENT_2D_HPP

#include "types.hpp"

namespace Engine::Math {
struct LineSegment2D {
  vec2 start;
  vec2 end;

  bool Intersection(const LineSegment2D &other,
                    vec2 *intersectionPoint = nullptr) const;
  bool IsAtLeftSide(const vec2 &point) const;

  float DistanceSqr(const vec2 &point) const;
  float Distance(const vec2 &point) const;
};
} // namespace Engine::Math

#endif