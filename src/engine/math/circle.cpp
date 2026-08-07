#include "circle.hpp"
#include "ray_2d.hpp"

namespace Engine::Math {

bool Circle::IsPointInside(const vec2 &point) const {
    return glm::distance2(point, center) <= radius2;
}
Circle Circle::Circumcircle(const vec2 &a, const vec2 &b,
                            const vec2 &c) {

    const vec2 ab = b - a;
    const vec2 ac = c - a;
    vec2 intersection;
    Ray2D r0 = {a + ab * 0.5f, {ab.y, -ab.x}};
    Ray2D r1 = {a + ac * 0.5f, {ac.y, -ac.x}};
    if (r0.Intersection(r1, &intersection))
        return Circle{intersection, glm::distance2(intersection, a)};

    return Circle{intersection, -1};
}

} // namespace Engine::Math