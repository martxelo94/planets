#if !NDEBUG

#include <CppUTest/TestHarness.h>
#include <CppUTest/UtestMacros.h>

#include "engine/engine.hpp"
#include "engine/core/window.hpp"
#include "engine/math/animation_curve.hpp"
#include "engine/graphics/text.hpp"
#include "engine/graphics/primitive.hpp"

using namespace Engine;

namespace {
void StartGraphics() {
    Engine::InitGLFW();
    window.Init();
    primitive.Init();
    text.Init();
}
void ShutdownGraphics() {
    // bloquea la app
    while (window.GetKey(GLFW_KEY_ENTER) != GLFW_PRESS) {
    }
    text.Free();
    primitive.Free();
    window.Free();
    Engine::FreeGLFW();
}
} // namespace

TEST_GROUP(AnimationTestGroup){};

TEST(AnimationTestGroup, BlockInterpolation) {
    StartGraphics();

    AnimationCurve<float> curve;
    curve.frames = {
        {0.0f, 0.0f}, {1.0f, 1.0f}};

    ShutdownGraphics();
}

#endif