#include "line_segment_2d.hpp"

namespace Engine::Math {

bool LineSegment2D::Intersection(const LineSegment2D &other,
                                 vec2 *intersectionPoint) const {
  const vec2 d0 = start - end;
  const vec2 d1 = other.start - other.end;
  const float det0 = d0.x * d1.y - d0.y * d1.x;
  if (glm::epsilonEqual(det0, 0.0f, FLT_EPSILON))
    return false;
  const float invDet0 = 1.0f / det0;
  const vec2 sDiff = start - other.start;
  const float det1 = sDiff.x * d1.y - sDiff.y * d1.x;
  const float t = det1 * invDet0;
  if (t > 1 || t < 0)
    return false;
  const float det2 = d0.x * sDiff.y - d0.y * sDiff.x;
  const float u = -det2 * invDet0;
  if (u > 1 || u < 0)
    return false;
  const vec2 result = start - d0 * t;
  intersectionPoint->x = result.x;
  intersectionPoint->y = result.y;
  return true;
}

bool LineSegment2D::IsAtLeftSide(const vec2 &point) const {
  const vec2 a = end - start;
  const vec2 b = point - start;
  const float det = glm::determinant(mat2(a, b));
  return det > 0.0f;
}

float LineSegment2D::DistanceSqr(const vec2 &point) const {
  const vec2 segmentDiff = end - start;
  const float dist2 = glm::length2(segmentDiff);
  if (glm::epsilonEqual(dist2, 0.0f, FLT_EPSILON))
    return glm::distance2(point, start);
  float t = glm::dot(point - start, segmentDiff) / dist2;
  t = glm::max(0.0f, glm::min(1.0f, t));
  const vec2 projection = start + segmentDiff * t;
  return glm::distance2(point, projection);
}

float LineSegment2D::Distance(const vec2 &point) const {
  return sqrt(DistanceSqr(point));
}
} // namespace Engine::Math