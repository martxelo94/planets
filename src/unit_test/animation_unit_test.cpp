#if !NDEBUG

#include <CppUTest/TestHarness.h>
#include <CppUTest/UtestMacros.h>

#include "engine/engine.hpp"
#include "engine/core/debug.hpp"
#include "engine/core/window.hpp"
#include "engine/math/animation_curve.hpp"
#include "engine/graphics/text.hpp"
#include "engine/graphics/primitive.hpp"

using namespace Engine;

namespace {
void StartTest() {
    Engine::InitGLFW();
    window.Init();
    primitive.Init();
    text.Init();
}
bool LoopTest() {
    bool success = false;
    bool fail = false;
    // bloquea la app
    while (true) {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        text.Draw("Press E: SUCCESS / Press Q: FAIL", {0, window.GetHeight()}, 12, Color32::white);

        success = window.GetKey(GLFW_KEY_E) == GLFW_PRESS;
        fail = window.GetKey(GLFW_KEY_Q) == GLFW_PRESS;
        text.DrawFrame();
        window.SwapBuffers();
        window.PollEvents();

        if (success || fail)
            break;
    }
    Engine::debug.info("You exited test loop as %s", (success? "SUCCESS" : "FAIL"));
    if (success)
        return true;
    return false;
}
void ShutdownTest() {

    text.Free();
    primitive.Free();
    window.Free();
    Engine::FreeGLFW();
}
} // namespace

TEST_GROUP(AnimationTestGroup){};

TEST(AnimationTestGroup, BlockInterpolation) {
    StartTest();

    AnimationCurve<float> curve;
    curve.frames = {
        {0.0f, 0.0f}, {1.0f, 1.0f}};
    curve.method = Interpolation::Method::BLOCK;

    bool result = LoopTest();
    ShutdownTest();
    CHECK(result);
}

#endif