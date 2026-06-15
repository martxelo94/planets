#include "ray_2d.hpp"

namespace Engine::Math {

bool Ray2D::Intersection(const Ray2D &other, vec2 *intersectionPoint) const {
  const float det0 =
      direction.x * other.direction.y - direction.y * other.direction.x;
  if (glm::epsilonEqual(det0, 0.0f, FLT_EPSILON))
    return false;
  const float invDet0 = 1.0f / det0;
  const float t = ((origin.x - other.origin.x) * other.direction.y -
                   (origin.y - other.origin.y) * other.direction.x) *
                  invDet0;
  const vec2 result = origin - direction * t;
  intersectionPoint->x = result.x;
  intersectionPoint->y = result.y;
  return true;
}

bool Ray2D::IsAtLeftSide(const vec2 &point) const {
  const vec2 b = point - origin;
  const float det = glm::determinant(mat2(direction, b));
  return det > 0.0f;
}

float Ray2D::DistanceSqr(const vec2 &point) const {
  const vec2 segmentDiff = direction - origin;
  const float dist2 = glm::length2(direction);
  assert(!glm::epsilonEqual(dist2, 0.0f, FLT_EPSILON));
  const float t = glm::dot(point - origin, segmentDiff) / dist2;
  const vec2 projection = origin + segmentDiff * t;
  return glm::distance2(point, projection);
}

float Ray2D::Distance(const vec2 &point) const {
  return sqrt(DistanceSqr(point));
}
} // namespace Engine::Math