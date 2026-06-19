#include "triangle_2d.hpp"
#include "line_segment_2d.hpp"

namespace Engine::Math {

Triangle2D::Triangle2D(const vec2 &a, const vec2 &b, const vec2 &c)
    : a(a), b(b), c(c) {}
Triangle2D::Triangle2D(const std::array<vec2, 3> &p)
    : a(p[0]), b(p[1]), c(p[2]) {}

void Triangle2D::BarycentricCoordinates(const vec2 &point, float *u, float *v,
                                        float *w) const {
  const vec2 p_t3 = point - c;
  const float invDet = 1.0f / Determinant();
  ;
  *u = invDet * glm::determinant(mat2(p_t3, b - c));
  // *t = invDet * (triangle.a.x * triangle.b.y - triangle.a.y * triangle.b.x +
  //                (triangle.a.y * triangle.b.x) * point.x +
  //                (triangle.b.x - triangle.a.x) * point.y);
  *v = invDet * glm::determinant(mat2(p_t3, c - a));
  // *s = invDet * (triangle.a.y * triangle.c.x - triangle.a.x * triangle.c.y +
  //               (triangle.c.y - triangle.a.y) * point.x +
  //               (triangle.a.x - triangle.c.x) * point.y);
  *w = 1.0f - (*u + *v);
}

void Triangle2D::BarycentricCoordinates(const vec2 &point, vec3 *v) const {
  BarycentricCoordinates(point, &v->x, &v->y, &v->z);
}

vec3 Triangle2D::BarycentricCoordinates(const vec2 &point) const {
  vec3 v;
  BarycentricCoordinates(point, &v);
  return v;
}

bool Triangle2D::IsPointInside(const vec2 &point) const {
  float u, v, w;
  BarycentricCoordinates(point, &u, &v, &w);
  return (u >= 0 && u <= 1) && (v >= 0 && v <= 1) && (w >= 0 && w <= 1);
}

float Triangle2D::Area() const { return 0.5f * Determinant(); }

float Triangle2D::Determinant() const {
  return glm::determinant(mat2(a - c, b - c));
}

int Triangle2D::IsClockwise() const {
  const float det = Determinant();
  return det < 0;
}

int Triangle2D::IsCounterClockwise() const {
  const float det = Determinant();
  return det > 0;
}

int Triangle2D::IsDegenerate() const {
  const float det = Determinant();
  return det == 0;
}

void Triangle2D::SortPointsCCW() {
  const float invScale = 1.0f / 3;
  const vec2 averagePoint = (a + b + c) * invScale;
  LineSegment2D ls = {averagePoint, a};
  if (ls.IsAtLeftSide(c)) {
    std::swap(b, c);
  }
}
} // namespace Engine::Math