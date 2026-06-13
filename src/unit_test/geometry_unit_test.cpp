#if !NDEBUG
#include <raymath.h>
#include <CppUTest/UtestMacros.h>
#include <CppUTest/TestHarness.h>
#include "engine/core/geometry.h"

TEST_GROUP(GeometryTestGroup){};

TEST(GeometryTestGroup, SortTriangleCounterClockWisePASS){
    Triangle t = {Vector2{0, 1},{-1, 0},{1, 0}};
    Triangle cpy = t;
    SortTriangleCCW(&t);
    CHECK(t.a == cpy.a);
    CHECK(t.b == cpy.b);
    CHECK(t.c == cpy.c);
}
TEST(GeometryTestGroup, SortTriangleCounterClockWiseFAIL){
    Triangle t = {Vector2{0, 1},{1, 0},{-1, 0}};
    Triangle cpy = t;
    SortTriangleCCW(&t);
    CHECK(t.a == cpy.a);
    CHECK(t.b == cpy.c);
    CHECK(t.c == cpy.b);
}
TEST(GeometryTestGroup, IsTriangleCounterClockWise){
    Triangle t = {Vector2{1, 0},{0, 1},{-1, 0}};
    bool result = IsTriangleCounterClockwise(t);
    CHECK(result);
}
TEST(GeometryTestGroup, IsTriangleClockWise){
    Triangle t = {Vector2{-1, 0},{0, 1},{1, 0}};
    bool result = IsTriangleClockwise(t);
    CHECK(result);
}
TEST(GeometryTestGroup, TriangleContainsPoint){
    Vector2 p = {0,0};
    Triangle t = {Vector2{-1, -1}, {1, -1}, {0, 1}};
    bool result = IsPointInsideTriangle(p, t);
    CHECK(result);
}
TEST(GeometryTestGroup, TriangleContainsPointOnEdge){
    Vector2 p = {0,-1};
    Triangle t = {Vector2{-1, -1}, {1, -1}, {0, 1}};
    bool result = IsPointInsideTriangle(p, t);
    CHECK(result);
}
TEST(GeometryTestGroup, TriangleContainsPointOnPoint){
    Vector2 p = {-1,-1};
    Triangle t = {Vector2{-1, -1}, {1, -1}, {0, 1}};
    bool result = IsPointInsideTriangle(p, t);
    CHECK(result);
}
TEST(GeometryTestGroup, CheckTriangleDegenerate){
    Triangle t = {Vector2{0, 0},{1, 0},{-1, 0}};
    bool result = IsTriangleDegenerate(t);
    CHECK(result);
    t.a = {0, 1};
    result = IsTriangleDegenerate(t);
    CHECK_FALSE(result);
}
TEST(GeometryTestGroup, BarycentricCoordinatesCCW){
    Triangle tri = {Vector2{1, 0},{0, 1},{-1, 0}};
    Vector2 p = tri.a;
    float t, s;
    GetBarycentricCoordinates(p, tri, &t, &s);
    CHECK(FloatEquals(t, 1));
    CHECK(FloatEquals(s, 0));
    p = tri.b;
    GetBarycentricCoordinates(p, tri, &t, &s);
    CHECK(FloatEquals(t, 0));
    CHECK(FloatEquals(s, 1));
}
TEST(GeometryTestGroup, CheckIsAtLeftSide){
    Vector2 p = {0,0};
    LineSegment segment = {{1, -1}, {1,1}};
    bool result = IsAtLeftSide(p, segment);
    CHECK(result);
}
TEST(GeometryTestGroup, CheckIsAtLeftSideOverLine){
    Vector2 p = {1,0};
    LineSegment segment = {{1, -1}, {1,1}};
    bool result = IsAtLeftSide(p, segment);
    CHECK(!result);
}
TEST(GeometryTestGroup, CheckDistancePointToLine){
    Vector2 p = {0,0};
    LineSegment segment = {{0, -1}, {0,1}};
    float distance = DistancePointToLine(p, segment);
    CHECK_EQUAL(0.0f, distance);
    p = {-1, -1};
    distance = DistancePointToLine(p, segment);
    CHECK_EQUAL(1.0f, distance);
}
TEST(GeometryTestGroup, CircumcircleGOOD){
    Triangle t = {(Vector2){0,0},{1,0},{0, 1}};
    float diameter = Vector2Distance(t.p[2], t.p[1]);
    float radius = diameter * 0.5f;
    float radius2 = radius * radius;
    Circle c = GetCircumcircle(t.a, t.b, t.c);
    CHECK(FloatEquals(radius2, c.radius2));
}

TEST(GeometryTestGroup, CircumcircleBAD){
    Triangle t = {(Vector2){-1,0},{0,0},{1, 0}};
    Circle c = GetCircumcircle(t.a, t.b, t.c);
    CHECK(FloatEquals(-1, c.radius2));
}
TEST(GeometryTestGroup, LineToLineIntersectionPASS_1){
    Vector2 p0 = {-1, 0};
    Vector2 p1 = {1, 0};
    Vector2 d0 = {1, 1};
    Vector2 d1 = {-1, 1};
    Vector2 intersection;
    bool result = LineToLineIntersection(p0, d0, p1, d1, &intersection);
    CHECK(result);
}
TEST(GeometryTestGroup, LineToLineIntersectionPASS_2){
    Vector2 p0 = {-1, 0};
    Vector2 d0 = {2, 0};
    Vector2 p1 = {0, -1};
    Vector2 d1 = {0, 2};
    Vector2 intersection;
    const Vector2 expectedIntersection = {0,0};
    bool result = LineToLineIntersection(p0, d0, p1, d1, &intersection);
    CHECK(result);
    CHECK(FloatEquals(intersection.x, expectedIntersection.x));
    CHECK(FloatEquals(intersection.y, expectedIntersection.y));
}
TEST(GeometryTestGroup, LineToLineIntersectionFAIL){
    Vector2 p0 = {-1, 0};
    Vector2 p1 = {1, 0};
    Vector2 d0 = {0, 1}, d1 = {0, 1};
    Vector2 intersection;
    bool result = LineToLineIntersection(p0, d0, p1, d1, &intersection);
    CHECK_FALSE(result);
}
TEST(GeometryTestGroup, LineSegmentIntersectionPASS){
    LineSegment l0 = {{-1, -1}, {1,1}};
    LineSegment l1 = {{1, -1}, {-1,1}};
    Vector2 intersection;
    bool result = LineSegmentIntersection(l0, l1, &intersection);
    CHECK(result);
}
TEST(GeometryTestGroup, LineSegmentIntersectionFAIL_1){
    // l1 extension intersects l0
    LineSegment l0 = {{0, -1}, {0,1}};
    LineSegment l1 = {{2, 0}, {1,0}};
    Vector2 intersection;
    bool result = LineSegmentIntersection(l0, l1, &intersection);
    CHECK_FALSE(result);
}
TEST(GeometryTestGroup, LineSegmentIntersectionFAIL_2){
    // l1 extension does not intersect l0
    LineSegment l0 = {{0, -1}, {0,1}};
    LineSegment l1 = {{2, 0}, {-1,10}};
    Vector2 intersection;
    bool result = LineSegmentIntersection(l0, l1, &intersection);
    CHECK_FALSE(result);
}
#endif