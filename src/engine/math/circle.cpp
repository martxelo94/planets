#include "circle.hpp"
#include "line_segment_2d.hpp"

namespace Engine::Math {

bool Circle::IsPointInside(const glm::vec2 &point) const {
  return glm::distance2(point, center) <= radius2;
}
Circle Circle::Circumcircle(const glm::vec2 &a, const glm::vec2 &b,
                            const glm::vec2 &c) {

  const vec2 ab = b - a;
  const vec2 ac = c - a;
  vec2 intersection;
  LineSegment2D l0 = {a + ab * 0.5f, {ab.y, -ab.x}};
  LineSegment2D l1 = {a + ac * 0.5f, {ac.y, -ac.x}};
  if(l0.Intersection(l1, &intersection))
    return (Circle){intersection, glm::distance2(intersection, a)};

  return (Circle){intersection, -1};
}

} // namespace Engine::Math