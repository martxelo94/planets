#ifndef GEOMETRY_H
#define GEOMETRY_H

#include <raymath.h>
#ifdef __cplusplus
extern "C" {
#endif
#pragma region Types
typedef struct Circle {
  Vector2 center;
  float radius2;
} Circle;
typedef struct LineSegment {
  Vector2 start;
  Vector2 end;
} LineSegment;
typedef struct Triangle {
  union {
    struct {
      Vector2 a, b, c;
    };
    Vector2 p[3];
  };
} Triangle;
#pragma endregion
#pragma region Circle
int IsPointInsideCircle(const Vector2 point, const Circle circle);
Circle GetCircumcircle(const Vector2 a, const Vector2 b, const Vector2 c);
#pragma endregion
#pragma region LineSegment
int LineToLineIntersection(const Vector2 p0, const Vector2 d0, const Vector2 p1,
                           const Vector2 d1, Vector2 *intersectionPoint);

int LineSegmentIntersection(const LineSegment l0, const LineSegment l1, Vector2 *intersectionPoint);

float DistanceSqrPointToSegment(const Vector2 point,
                                const LineSegment lineSegment);
float DistancePointToSegment(const Vector2 point,
                             const LineSegment lineSegment);
float DistanceSqrPointToLine(const Vector2 point,
                             const LineSegment lineSegment);
float DistancePointToLine(const Vector2 point, const LineSegment lineSegment);
float Vector2CrossProduct(const Vector2 a, const Vector2 b);
int IsAtLeftSide(const Vector2 point, const LineSegment lineSegment);
#pragma endregion
#pragma region Triangle
void GetBarycentricCoordinates(const Vector2 point, const Triangle triangle,
                               float *t, float *s);
int IsPointInsideTriangle(const Vector2 point, const Triangle triangle);
float TriangleArea(const Triangle triangle);
float TriangleDeterminant(const Triangle triangle);
int IsTriangleClockwise(const Triangle triangle);
int IsTriangleCounterClockwise(const Triangle triangle);
void SortTriangleCCW(Triangle *triangle);
int IsTriangleDegenerate(const Triangle triangle);
#pragma endregion
#pragma region Plane3D
Vector3 ProjectVector3ToPlane(const Vector3 v, const Vector3 n);
Vector3 ProjectPointToPlane(const Vector3 p, const Vector3 origin,
                            const Vector3 normal);
#pragma endregion
#pragma region Other
Vector2 ComputeAveragePoint(const Vector2 *points, const int size);
float ComputeVolume(const float mass, const float density);
float ComputeDensity(const float mass, const float volume);
float ComputeMass(const float density, const float volume);
float ComputeSphereVolume(const float radius);
float ComputeSphereRadiusFromVolume(const float volume);
float ComputeSphereRadiusFromArea(const float area);
float ComputeSphereArea(const float radius);
float ComputeSphereRadiusFromMassAndDensity(const float mass,
                                            const float density);
float ComputeMassFromSphereRadiusAndDensity(const float radius,
                                            const float density);
float ComputeDensityFromSphereRadiusAndMass(const float radius,
                                            const float mass);
#pragma endregion

#ifdef __cplusplus
}
#endif
#endif
