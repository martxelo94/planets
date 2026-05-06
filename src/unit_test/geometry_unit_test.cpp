#if !NDEBUG
#include <CppUTest/TestHarness.h>
#include "../utility/geometry.h"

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
TEST(GeometryTestGroup, CheckTriangleDegenerate){
    Triangle t = {Vector2{0, 1},{1, 0},{-1, 0}};
    Triangle cpy = t;
    SortTriangleCCW(&t);
    CHECK(t.a == cpy.a);
    CHECK(t.b == cpy.c);
    CHECK(t.c == cpy.b);
}

#endif