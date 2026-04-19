#include "geometry.h"
#include <math.h>
#include <raymath.h>
#include <stdbool.h>

int IsPointInsideCircle(Vector2 point, Circle circle) {
  return Vector2DistanceSqr(circle.center, point) <= circle.radius2;
}
Circle GetCircumcircle(Vector2 a, Vector2 b, Vector2 c) {
  Vector2 ab = Vector2Subtract(b, a);
  Vector2 ac = Vector2Subtract(c, a);
  Vector2 intersection;
  if (LineToLineIntersection(Vector2Add(a, Vector2Scale(ab, 0.5f)),
                             (Vector2){ab.y, -ab.x},
                             Vector2Add(a, Vector2Scale(ac, 0.5f)),
                             (Vector2){ac.y, -ac.x}, &intersection))
    return (Circle){intersection, Vector2DistanceSqr(intersection, a)};

  return (Circle){intersection, -1};
}

int LineToLineIntersection(Vector2 p0, Vector2 d0, Vector2 p1, Vector2 d1,
                           Vector2 *intersectionPoint) {
  float det0 = d0.x * d1.y - d0.y * d1.x;
  if (!FloatEquals(det0, 0.0f)) {
    float t = ((p0.x - p1.x) * d1.y - (p0.y - p1.y) * d1.x) / det0;
    Vector2 result = Vector2Subtract(p0, Vector2Scale(d0, t));
    intersectionPoint->x = result.x;
    intersectionPoint->y = result.y;
    return true;
  }
  return false;
}
int IsPointInsideTriangle(Vector2 point, Vector2 a, Vector2 b, Vector2 c){
    int result = IsAtLeftSide(point, (LineSegment){a, b});
    if(result) return IsAtLeftSide(point, (LineSegment){b, c}) && IsAtLeftSide(point, (LineSegment){c, a});
    return !IsAtLeftSide(point, (LineSegment){b, c}) && !IsAtLeftSide(point, (LineSegment){c, a});
}
float DistancePointToLine(Vector2 point, LineSegment lineSegment){
  return ((lineSegment.end.x - lineSegment.start.x) * (point.y - lineSegment.start.y) - (lineSegment.end.y - lineSegment.start.y) * (point.x - lineSegment.start.x));
}
int IsAtLeftSide(Vector2 point, LineSegment lineSegment){
  return DistancePointToLine(point, lineSegment) > 0.0f;
}
float ComputeVolume(float mass, float density) {
  return mass / density;
}
float ComputeDensity(float mass, float volume){
  return mass / volume;
}
float ComputeMass(float density, float volume){
  return density * volume;
}
float ComputeSphereVolume(float radius){
  return (4.0f / 3.0f) * PI * pow(radius, 3);
}
float ComputeSphereRadiusFromVolume(float volume){
  return pow(volume / ((4.0f / 3.0f) * PI), 1.0f / 3.0f);
}
float ComputeSphereRadiusFromArea(float area){
  return sqrt(area / (4.0f * PI));
}
float ComputeSphereArea(float radius){
  return 4 * PI * radius * radius;
}
float ComputeSphereRadiusFromMassAndDensity(float mass, float density){
  return ComputeSphereRadiusFromVolume(ComputeVolume(mass, density));
}
float ComputeMassFromSphereRadiusAndDensity(float radius, float density){
  return ComputeMass(density, ComputeSphereVolume(radius));
}
float ComputeDensityFromSphereRadiusAndMass(float radius, float mass){
  return ComputeDensity(mass, ComputeSphereVolume(radius));
}


Vector3 ProjectVector3ToPlane(Vector3 v, Vector3 n){
  return Vector3Subtract(v, Vector3Scale(n, Vector3DotProduct(v, n)));
}
Vector3 ProjectPointToPlane(Vector3 p, Vector3 origin, Vector3 normal){
  return Vector3Subtract(p, Vector3Scale(normal, Vector3DotProduct(normal, Vector3Subtract(p, origin))));
}