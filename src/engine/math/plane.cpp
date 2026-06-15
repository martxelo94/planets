#include "plane.hpp"

namespace Engine::Math {

Plane::Plane(const vec3 &normal, const vec3 &point)
    : normal(normal), dot(glm::dot(normal, point)) {
  assert(!glm::epsilonEqual(glm::length2(normal), 0.f, FLT_EPSILON));
}

Plane::Plane(const vec3 &p0, const vec3 &p1, const vec3 &p2)
    : normal(glm::normalize(glm::cross(p1 - p0, p2 - p0))),
      dot(glm::dot(normal, p0)) {
  assert(!glm::epsilonEqual(glm::length2(normal), 0.f, FLT_EPSILON));
}

vec3 Plane::Point() const {
  const float len2 = glm::length2(normal);
  return normal * dot / len2;
}

vec3 Plane::ProjectVector(const vec3 &v) const {
  return v - normal * glm::dot(v, normal);
}

vec3 Plane::ProjectPoint(const vec3 &p) const {
  const vec3 origin = Point();
  return p - normal * glm::dot(normal, p - origin);
}
} // namespace Engine::Math