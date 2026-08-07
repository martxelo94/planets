#include "engine/defines.hpp"
#if DEBUG_MODE
#include "engine/math/circle.hpp"
#include "engine/math/geometry.hpp"
#include "engine/math/line_segment_2d.hpp"
#include "engine/math/ray_2d.hpp"
#include "engine/math/triangle_2d.hpp"
#include "engine/math/types.hpp"
#include <CppUTest/TestHarness.h>
#include <CppUTest/UtestMacros.h>

using namespace Engine;
using namespace Engine::Math;

TEST_GROUP(GeometryTestGroup){};

TEST(GeometryTestGroup, SortTriangleCounterClockWisePASS) {
    Triangle2D t = {vec2{0, 1}, {-1, 0}, {1, 0}};
    Triangle2D cpy = t;
    t.SortPointsCCW();
    CHECK(t.a == cpy.a);
    CHECK(t.b == cpy.b);
    CHECK(t.c == cpy.c);
}
TEST(GeometryTestGroup, SortTriangleCounterClockWiseFAIL) {
    Triangle2D t = {vec2{0, 1}, {1, 0}, {-1, 0}};
    Triangle2D cpy = t;
    t.SortPointsCCW();
    CHECK(t.a == cpy.a);
    CHECK(t.b == cpy.c);
    CHECK(t.c == cpy.b);
}
TEST(GeometryTestGroup, IsTriangleCounterClockWise) {
    Triangle2D t = {vec2{1, 0}, {0, 1}, {-1, 0}};
    bool result = t.IsCounterClockwise();
    CHECK(result);
}
TEST(GeometryTestGroup, IsTriangleClockWise) {
    Triangle2D t = {vec2{-1, 0}, {0, 1}, {1, 0}};
    bool result = t.IsClockwise();
    CHECK(result);
}
TEST(GeometryTestGroup, TriangleContainsPoint) {
    vec2 p = {0, 0};
    Triangle2D t = {vec2{-1, -1}, {1, -1}, {0, 1}};
    bool result = t.IsPointInside(p);
    CHECK(result);
}
TEST(GeometryTestGroup, TriangleContainsPointOnEdge) {
    vec2 p = {0, -1};
    Triangle2D t = {vec2{-1, -1}, {1, -1}, {0, 1}};
    bool result = t.IsPointInside(p);
    CHECK(result);
}
TEST(GeometryTestGroup, TriangleContainsPointOnPoint) {
    vec2 p = {-1, -1};
    Triangle2D t = {vec2{-1, -1}, {1, -1}, {0, 1}};
    bool result = t.IsPointInside(p);
    CHECK(result);
}
TEST(GeometryTestGroup, CheckTriangleDegenerate) {
    Triangle2D t = {vec2{0, 0}, {1, 0}, {-1, 0}};
    bool result = t.IsDegenerate();
    CHECK(result);
    t.a = {0, 1};
    result = t.IsDegenerate();
    CHECK_FALSE(result);
}
TEST(GeometryTestGroup, BarycentricCoordinatesCCW) {
    Triangle2D tri = {vec2{1, 0}, {0, 1}, {-1, 0}};
    vec2 p = tri.a;
    float t, s, u;
    tri.BarycentricCoordinates(p, &t, &s, &u);
    CHECK(glm::epsilonEqual(t, 1.f, FLT_EPSILON));
    CHECK(glm::epsilonEqual(s, 0.f, FLT_EPSILON));
    p = tri.b;
    tri.BarycentricCoordinates(p, &t, &s, &u);
    CHECK(glm::epsilonEqual(t, 0.f, FLT_EPSILON));
    CHECK(glm::epsilonEqual(s, 1.f, FLT_EPSILON));
}
TEST(GeometryTestGroup, CheckIsAtLeftSide) {
    vec2 p = {0, 0};
    LineSegment2D segment = {{1, -1}, {1, 1}};
    bool result = segment.IsAtLeftSide(p);
    CHECK(result);
}
TEST(GeometryTestGroup, CheckIsAtLeftSideOverLine) {
    vec2 p = {1, 0};
    LineSegment2D segment = {{1, -1}, {1, 1}};
    bool result = segment.IsAtLeftSide(p);
    CHECK(!result);
}
TEST(GeometryTestGroup, CheckDistancePointToLine) {
    vec2 p = {0, 0};
    LineSegment2D segment = {{0, -1}, {0, 1}};
    float distance = segment.Distance(p);
    CHECK_EQUAL(0.0f, distance);
    p = {-1, -1};
    distance = segment.Distance(p);
    CHECK_EQUAL(1.0f, distance);
}
TEST(GeometryTestGroup, CircumcircleGOOD) {
    Triangle2D t = {vec2{0, 0}, {1, 0}, {0, 1}};
    float diameter = glm::distance(t.c, t.b);
    float radius = diameter * 0.5f;
    float radius2 = radius * radius;
    Circle c = Circle::Circumcircle(t.a, t.b, t.c);
    CHECK(glm::epsilonEqual(radius2, c.radius2, FLT_EPSILON));
}

TEST(GeometryTestGroup, CircumcircleBAD) {
    Triangle2D t = {vec2{-1, 0}, {0, 0}, {1, 0}};
    Circle c = Circle::Circumcircle(t.a, t.b, t.c);
    CHECK(glm::epsilonEqual(-1.f, c.radius2, FLT_EPSILON));
}
TEST(GeometryTestGroup, RayToRayIntersectionPASS_1) {
    vec2 p0 = {-1, 0};
    vec2 p1 = {1, 0};
    vec2 d0 = {1, 1};
    vec2 d1 = {-1, 1};
    Ray2D r0{p0, d0}, r1{p1, d1};
    vec2 intersection;
    bool result = r0.Intersection(r1, &intersection);
    CHECK(result);
}
TEST(GeometryTestGroup, RayToRayIntersectionPASS_2) {
    vec2 p0 = {-1, 0};
    vec2 d0 = {2, 0};
    vec2 p1 = {0, -1};
    vec2 d1 = {0, 2};
    Ray2D r0{p0, d0}, r1{p1, d1};
    vec2 intersection;
    const vec2 expectedIntersection = {0, 0};
    bool result = r0.Intersection(r1, &intersection);
    CHECK(result);
    CHECK(glm::epsilonEqual(intersection.x, expectedIntersection.x, FLT_EPSILON));
    CHECK(glm::epsilonEqual(intersection.y, expectedIntersection.y, FLT_EPSILON));
}
TEST(GeometryTestGroup, RayToRayIntersectionFAIL) {
    vec2 p0 = {-1, 0};
    vec2 p1 = {1, 0};
    vec2 d0 = {0, 1}, d1 = {0, 1};
    Ray2D r0{p0, d0}, r1{p1, d1};
    vec2 intersection;
    bool result = r0.Intersection(r1, &intersection);
    CHECK_FALSE(result);
}
TEST(GeometryTestGroup, LineSegmentIntersectionPASS) {
    LineSegment2D l0 = {{-1, -1}, {1, 1}};
    LineSegment2D l1 = {{1, -1}, {-1, 1}};
    vec2 intersection;
    bool result = l0.Intersection(l1, &intersection);
    CHECK(result);
}
TEST(GeometryTestGroup, LineSegmentIntersectionFAIL_1) {
    // l1 extension intersects l0
    LineSegment2D l0 = {{0, -1}, {0, 1}};
    LineSegment2D l1 = {{2, 0}, {1, 0}};
    vec2 intersection;
    bool result = l0.Intersection(l1, &intersection);
    CHECK_FALSE(result);
}
TEST(GeometryTestGroup, LineSegmentIntersectionFAIL_2) {
    // l1 extension does not intersect l0
    LineSegment2D l0 = {{0, -1}, {0, 1}};
    LineSegment2D l1 = {{2, 0}, {-1, 10}};
    vec2 intersection;
    bool result = l0.Intersection(l1, &intersection);
    CHECK_FALSE(result);
}
#endif