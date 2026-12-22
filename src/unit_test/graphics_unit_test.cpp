#include "engine/graphics/color_gradient.hpp"

#include <CppUTest/TestHarness.h>
#include <CppUTest/UtestMacros.h>

using namespace Engine;

TEST_GROUP(GraphicsTestGroup){};

TEST(GraphicsTestGroup, ColorGradientOutOfBoudnsIsOk) {
    ColorGradient g;

    g.Add(0.0f, Color32::red);
    g.Add(0.5f, Color32::green);
    g.Add(1.0f, Color32::blue);

    Color32 c1 = Color32::red;
    Color32 c2 = g.GetLower(-1);
    CHECK_EQUAL(c1.r, c2.r);
    CHECK_EQUAL(c1.g, c2.g);
    CHECK_EQUAL(c1.b, c2.b);
    CHECK_EQUAL(c1.a, c2.a);

    c1 = Color32::blue;
    c2 = g.GetLower(2);
    CHECK_EQUAL(c1.r, c2.r);
    CHECK_EQUAL(c1.g, c2.g);
    CHECK_EQUAL(c1.b, c2.b);
    CHECK_EQUAL(c1.a, c2.a);

    c1 = Color32::red;
    c2 = g.GetUpper(-1);
    CHECK_EQUAL(c1.r, c2.r);
    CHECK_EQUAL(c1.g, c2.g);
    CHECK_EQUAL(c1.b, c2.b);
    CHECK_EQUAL(c1.a, c2.a);

    c1 = Color32::blue;
    c2 = g.GetUpper(2);
    CHECK_EQUAL(c1.r, c2.r);
    CHECK_EQUAL(c1.g, c2.g);
    CHECK_EQUAL(c1.b, c2.b);
    CHECK_EQUAL(c1.a, c2.a);
}

TEST(GraphicsTestGroup, ColorGradientGetUpperBound) {
    ColorGradient g;

    g.Add(0.0f, Color32::red);
    g.Add(0.5f, Color32::green);
    g.Add(1.0f, Color32::blue);

    Color32 c1 = Color32::red;
    Color32 c2 = g.GetUpper(0.0f);
    CHECK_EQUAL(c1.r, c2.r);
    CHECK_EQUAL(c1.g, c2.g);
    CHECK_EQUAL(c1.b, c2.b);
    CHECK_EQUAL(c1.a, c2.a);

    c1 = Color32::green;
    c2 = g.GetUpper(0.01f);
    CHECK_EQUAL(c1.r, c2.r);
    CHECK_EQUAL(c1.g, c2.g);
    CHECK_EQUAL(c1.b, c2.b);
    CHECK_EQUAL(c1.a, c2.a);

    c1 = Color32::green;
    c2 = g.GetUpper(0.5f);
    CHECK_EQUAL(c1.r, c2.r);
    CHECK_EQUAL(c1.g, c2.g);
    CHECK_EQUAL(c1.b, c2.b);
    CHECK_EQUAL(c1.a, c2.a);

    c1 = Color32::blue;
    c2 = g.GetUpper(0.51f);
    CHECK_EQUAL(c1.r, c2.r);
    CHECK_EQUAL(c1.g, c2.g);
    CHECK_EQUAL(c1.b, c2.b);
    CHECK_EQUAL(c1.a, c2.a);

    c1 = Color32::blue;
    c2 = g.GetUpper(1.1f);
    CHECK_EQUAL(c1.r, c2.r);
    CHECK_EQUAL(c1.g, c2.g);
    CHECK_EQUAL(c1.b, c2.b);
    CHECK_EQUAL(c1.a, c2.a);
}
TEST(GraphicsTestGroup, ColorGradientGetLowerBound) {
    ColorGradient g;

    g.Add(0.0f, Color32::red);
    g.Add(0.5f, Color32::green);
    g.Add(1.0f, Color32::blue);

    Color32 c1 = Color32::red;
    Color32 c2 = g.GetLower(0.45f);
    CHECK_EQUAL(c1.r, c2.r);
    CHECK_EQUAL(c1.g, c2.g);
    CHECK_EQUAL(c1.b, c2.b);
    CHECK_EQUAL(c1.a, c2.a);

    c1 = Color32::blue;
    c2 = g.GetLower(1.1f);
    CHECK_EQUAL(c1.r, c2.r);
    CHECK_EQUAL(c1.g, c2.g);
    CHECK_EQUAL(c1.b, c2.b);
    CHECK_EQUAL(c1.a, c2.a);
}
TEST(GraphicsTestGroup, ColorGradientAddOverride) {
    ColorGradient g;
    g.Add(0.0f, Color32::red);
    g.Add(0.5f, Color32::green);
    g.Add(1.0f, Color32::blue);

    const Color32 c2 = Color32::yellow;
    g.Add(0.5f, c2);
    CHECK_EQUAL(g.size(), 3);

    const Color32 c1 = g.Get(0.5f);
    CHECK_EQUAL(c1.r, c2.r);
    CHECK_EQUAL(c1.g, c2.g);
    CHECK_EQUAL(c1.b, c2.b);
    CHECK_EQUAL(c1.a, c2.a);
}
TEST(GraphicsTestGroup, ColorGradientGetExact) {
    ColorGradient g;
    g.Add(0.0f, Color32::red);
    g.Add(0.5f, Color32::green);
    g.Add(1.0f, Color32::blue);

    Color32 c1 = Color32::green;
    Color32 c2 = g.GetLower(0.5f);
    CHECK_EQUAL(c1.r, c2.r);
    CHECK_EQUAL(c1.g, c2.g);
    CHECK_EQUAL(c1.b, c2.b);
    CHECK_EQUAL(c1.a, c2.a);

    c1 = Color32::green;
    c2 = g.GetUpper(0.5f);
    CHECK_EQUAL(c1.r, c2.r);
    CHECK_EQUAL(c1.g, c2.g);
    CHECK_EQUAL(c1.b, c2.b);
    CHECK_EQUAL(c1.a, c2.a);
}
TEST(GraphicsTestGroup, ColorGradientAdd) {
    ColorGradient g;
    g.Add(0.0f, Color32::red);
    g.Add(0.5f, Color32::green);
    g.Add(1.0f, Color32::blue);
    CHECK_EQUAL(g.size(), 3);
}