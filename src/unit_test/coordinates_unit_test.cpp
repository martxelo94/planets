#include "engine/defines.hpp"
#if DEBUG_MODE
#include "engine/core/window.hpp"
#include "engine/graphics/camera_3d.hpp"
#include <CppUTest/TestHarness.h>
#include <CppUTest/UtestMacros.h>

using namespace Engine;

TEST_GROUP(CoordinatesTestGroup){};

TEST(CoordinatesTestGroup, CameraMouseToWorldFarPlane) {
    const vec2 windowSize = window.GetSize();
    const vec2 mousePos = windowSize * 0.5f; // middle of screen
    Camera3D camera;
    camera.position.z = -camera.far;
    vec3 worldPos = camera.ScreenToWorld(mousePos, camera.far);
    CHECK_EQUAL(worldPos.x, 0);
    CHECK_EQUAL(worldPos.y, 0);
    CHECK_EQUAL(worldPos.z, 0);
}

TEST(CoordinatesTestGroup, CameraMouseToWorldNearPlane) {
    const vec2 windowSize = window.GetSize();
    const vec2 mousePos = windowSize * 0.5f; // middle of screen
    Camera3D camera;
    camera.position.z = -camera.near;
    vec3 worldPos = camera.ScreenToWorld(mousePos, camera.near);
    CHECK_EQUAL(worldPos.x, 0);
    CHECK_EQUAL(worldPos.y, 0);
    CHECK_EQUAL(worldPos.z, 0);
}

TEST(CoordinatesTestGroup, NdcToWindowMatrixAndLinearEquationFunctionsAreEqual) {
    const vec2 windowSize = window.GetSize();
    vec2 ndcPos = {0, 0};
    vec2 windowPos1 = Window::NdcToWindow(windowSize, ndcPos);
    vec2 windowPos2 = Window::TransformNdcToWindow(windowSize) * vec3{ndcPos, 1};
    CHECK_EQUAL(windowPos1.x, windowPos2.x);
    CHECK_EQUAL(windowPos1.y, windowPos2.y);
}

TEST(CoordinatesTestGroup, WindowToNdcMatrixAndLinearEquationFunctionsAreEqual) {
    const vec2 windowSize = window.GetSize();
    vec2 windowPos = {0, 0};
    vec2 ndcPos1 = Window::WindowToNdc(windowSize, windowPos);
    vec2 ndcPos2 = Window::TransformWindowToNdc(windowSize) * vec3{windowPos, 1};
    CHECK_EQUAL(ndcPos1.x, ndcPos2.x);
    CHECK_EQUAL(ndcPos1.y, ndcPos2.y);
}

TEST(CoordinatesTestGroup, WindowToNdc3) {
    const vec2 windowSize = window.GetSize();
    vec2 windowPos = window.GetSize();

    // vec3 ndcPos = Window::WindowToNdc(windowSize) * vec3{windowPos, 1};
    vec3 ndcPos = Window::TransformWindowToNdc(windowSize) * vec3{windowPos, 1};
    CHECK_EQUAL(ndcPos.x, 1);
    CHECK_EQUAL(ndcPos.y, 1);
}

TEST(CoordinatesTestGroup, WindowToNdc2) {
    const vec2 windowSize = window.GetSize();
    vec2 windowPos = {windowSize.x, 0};

    vec3 ndcPos = Window::TransformWindowToNdc(windowSize) * vec3{windowPos, 1};
    CHECK_EQUAL(ndcPos.x, 1);
    CHECK_EQUAL(ndcPos.y, -1);
}

TEST(CoordinatesTestGroup, WindowToNdc1) {
    const vec2 windowSize = window.GetSize();
    vec2 windowPos = {0, 0};

    vec3 ndcPos = Window::TransformWindowToNdc(windowSize) * vec3{windowPos, 1};
    CHECK_EQUAL(ndcPos.x, -1);
    CHECK_EQUAL(ndcPos.y, -1);
}

TEST(CoordinatesTestGroup, NdcToWindow3) {
    const vec2 windowSize = window.GetSize();
    vec3 ndcPos = {1, 1, 1};

    vec3 windowPos = Window::TransformNdcToWindow(windowSize) * ndcPos;
    CHECK_EQUAL(windowPos.x, windowSize.x);
    CHECK_EQUAL(windowPos.y, windowSize.y);
}

TEST(CoordinatesTestGroup, NdcToWindow2) {
    const vec2 windowSize = window.GetSize();
    vec3 ndcPos = {-1, -1, 1};

    vec3 windowPos = Window::TransformNdcToWindow(windowSize) * ndcPos;
    CHECK_EQUAL(windowPos.x, 0);
    CHECK_EQUAL(windowPos.y, 0);
}

TEST(CoordinatesTestGroup, NdcToWindow1) {
    const vec2 windowSize = window.GetSize();
    vec3 ndcPos = {0, 0, 1};

    vec3 windowPos = Window::TransformNdcToWindow(windowSize) * ndcPos;
    CHECK_EQUAL(windowPos.x, windowSize.x / 2);
    CHECK_EQUAL(windowPos.y, windowSize.y / 2);
}

#endif