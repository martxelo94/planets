#include "geometry.h"
#include <raymath.h>
#include <stdbool.h>

#pragma region Circle
int IsPointInsideCircle(const Vector2 point, const Circle circle) {
  return Vector2DistanceSqr(circle.center, point) < circle.radius2;
}
Circle GetCircumcircle(const Vector2 a, const Vector2 b, const Vector2 c) {
  const Vector2 ab = Vector2Subtract(b, a);
  const Vector2 ac = Vector2Subtract(c, a);
  Vector2 intersection;
  if (LineToLineIntersection(Vector2Add(a, Vector2Scale(ab, 0.5f)),
                             (Vector2){ab.y, -ab.x},
                             Vector2Add(a, Vector2Scale(ac, 0.5f)),
                             (Vector2){ac.y, -ac.x}, &intersection))
    return (Circle){intersection, Vector2DistanceSqr(intersection, a)};

  return (Circle){intersection, -1};
}
#pragma endregion

#pragma region LineSegment
int LineToLineIntersection(const Vector2 p0, const Vector2 d0, const Vector2 p1,
                           const Vector2 d1, Vector2 *intersectionPoint) {
  const float det0 = d0.x * d1.y - d0.y * d1.x;
  if (FloatEquals(det0, 0.0f))
    return false;
  const float t = ((p0.x - p1.x) * d1.y - (p0.y - p1.y) * d1.x) / det0;
  Vector2 result = Vector2Subtract(p0, Vector2Scale(d0, t));
  intersectionPoint->x = result.x;
  intersectionPoint->y = result.y;
  return true;
}

float DistancePointToLine(const Vector2 point, const LineSegment lineSegment) {
  return ((lineSegment.end.x - lineSegment.start.x) *
              (point.y - lineSegment.start.y) -
          (lineSegment.end.y - lineSegment.start.y) *
              (point.x - lineSegment.start.x));
}
int IsAtLeftSide(const Vector2 point, const LineSegment lineSegment) {
  return DistancePointToLine(point, lineSegment) >= 0.0f;
}
#pragma endregion

#pragma region Triangle
void GetBarycentricCoordinates(const Vector2 point, const Triangle triangle,
                               float *t, float *s) {
  const float invDet = 1.0f / TriangleDeterminant(triangle);
  *s = invDet * (triangle.a.y * triangle.c.x - triangle.a.x * triangle.c.y +
                 (triangle.c.y - triangle.a.y) * point.x +
                 (triangle.a.x - triangle.c.x) * point.y);
  *t = invDet * (triangle.a.x * triangle.b.y - triangle.a.y * triangle.b.x +
                 (triangle.a.y * triangle.b.x) * point.x +
                 (triangle.b.x - triangle.a.x) * point.y);
}
// Triangle ABC in counter clockwise order
int IsPointInsideTriangle(const Vector2 point, const Triangle triangle) {
  float t, s;
  GetBarycentricCoordinates(point, triangle, &t, &s);
  return (s >= 0 && s <= 1) && (t >= 0 && t <= 1);
}
float TriangleArea(const Triangle triangle) {
  return 0.5f * TriangleDeterminant(triangle);
}
float TriangleDeterminant(const Triangle triangle) {
  return triangle.a.x * triangle.b.y * 1 + triangle.a.y * 1 * triangle.c.x +
         triangle.b.x * triangle.c.y * 1 - triangle.c.x * triangle.b.y * 1 -
         triangle.b.x * triangle.a.y * 1 - triangle.b.x * triangle.a.y * 1;
}
int IsTriangleClockwise(const Triangle triangle) {
  const float det = TriangleDeterminant(triangle);
  return det < 0;
}
int IsTriangleCounterClockwise(const Triangle triangle) {
  const float det = TriangleDeterminant(triangle);
  return det > 0;
}
void SortTriangleCCW(Triangle *triangle) {
  const float invScale = 1.0f / 3;
  const Vector2 averagePoint = {
      (triangle->a.x + triangle->b.x + triangle->c.x) * invScale,
      (triangle->a.y + triangle->b.y + triangle->c.y) * invScale};
  if (IsAtLeftSide(triangle->c, (const LineSegment){averagePoint, triangle->a})) {
    const Vector2 tmp = triangle->c;
    triangle->c = triangle->b;
    triangle->b = tmp;
  }
}

int IsTriangleDegenerate(const Triangle triangle) {
  const float ab2 = Vector2DistanceSqr(triangle.a, triangle.b);
  const float bc2 = Vector2DistanceSqr(triangle.b, triangle.c);
  const float ca2 = Vector2DistanceSqr(triangle.c, triangle.a);
  return ((ab2 + bc2) > ca2) && ((bc2 + ca2) > ab2) && ((ca2 + ab2) > bc2);
}
#pragma endregion

#pragma region Plane3D

Vector3 ProjectVector3ToPlane(const Vector3 v, const Vector3 n) {
  return Vector3Subtract(v, Vector3Scale(n, Vector3DotProduct(v, n)));
}
Vector3 ProjectPointToPlane(const Vector3 p, const Vector3 origin, const Vector3 normal) {
  return Vector3Subtract(
      p, Vector3Scale(normal,
                      Vector3DotProduct(normal, Vector3Subtract(p, origin))));
}

#pragma endregion

#pragma region Other
Vector2 ComputeAveragePoint(const Vector2 *points, const int size) {
  Vector2 result = Vector2Zero();
  for (int i = 0; i < size; ++i)
    result = Vector2Add(result, points[i]);
  const float invSize = 1.0f / (float)size;
  result = Vector2Scale(result, invSize);
  return result;
}
float ComputeVolume(const float mass, const float density) { return mass / density; }
float ComputeDensity(const float mass, const float volume) { return mass / volume; }
float ComputeMass(const float density, const float volume) { return density * volume; }
float ComputeSphereVolume(const float radius) {
  return (4.0f / 3.0f) * PI * pow(radius, 3);
}
float ComputeSphereRadiusFromVolume(const float volume) {
  return pow(volume / ((4.0f / 3.0f) * PI), 1.0f / 3.0f);
}
float ComputeSphereRadiusFromArea(const float area) {
  return sqrt(area / (4.0f * PI));
}
float ComputeSphereArea(const float radius) { return 4 * PI * radius * radius; }
float ComputeSphereRadiusFromMassAndDensity(const float mass, const float density) {
  return ComputeSphereRadiusFromVolume(ComputeVolume(mass, density));
}
float ComputeMassFromSphereRadiusAndDensity(const float radius, const float density) {
  return ComputeMass(density, ComputeSphereVolume(radius));
}
float ComputeDensityFromSphereRadiusAndMass(const float radius, const float mass) {
  return ComputeDensity(mass, ComputeSphereVolume(radius));
}
#pragma endregion
