#ifndef GEOMETRY_H
#define GEOMETRY_H

#include <raymath.h>
#ifdef __cplusplus
extern "C"
{
#endif
    typedef struct Circle
    {
        Vector2 center;
        float radius2;
    } Circle;
    typedef struct LineSegment
    {
        Vector2 start;
        Vector2 end;
    } LineSegment;
    typedef struct Triangle
    {
        Vector2 a, b, c;
    } Triangle;

    int IsPointInsideCircle(Vector2 point, Circle circle);
    Circle GetCircumcircle(Vector2 a, Vector2 b, Vector2 c);
    int LineToLineIntersection(Vector2 p0, Vector2 d0, Vector2 p1, Vector2 d1, Vector2 *intersecionPoint);
    int IsPointInsideTriangle(Vector2 point, Vector2 a, Vector2 b, Vector2 c);
    float TriangleArea(Vector2 a, Vector2 b, Vector2 c);
    float TriangleDeterminant(Vector2 a, Vector2 b, Vector2 c);
    int IsTriangleClockwise(Vector2 a, Vector2 b, Vector2 c);
    int IsTriangleCounterClockwise(Vector2 a, Vector2 b, Vector2 c);
    float DistancePointToLine(Vector2 point, LineSegment lineSegment);
    int IsAtLeftSide(Vector2 point, LineSegment lineSegment);

    float ComputeVolume(float mass, float density);
    float ComputeDensity(float mass, float volume);
    float ComputeMass(float density, float volume);
    float ComputeSphereVolume(float radius);
    float ComputeSphereRadiusFromVolume(float volume);
    float ComputeSphereRadiusFromArea(float area);
    float ComputeSphereArea(float radius);
    float ComputeSphereRadiusFromMassAndDensity(float mass, float density);
    float ComputeMassFromSphereRadiusAndDensity(float radius, float density);
    float ComputeDensityFromSphereRadiusAndMass(float radius, float mass);

    Vector3 ProjectVector3ToPlane(Vector3 v, Vector3 n);
    Vector3 ProjectPointToPlane(Vector3 p, Vector3 origin, Vector3 normal);
#ifdef __cplusplus
}
#endif
#endif
