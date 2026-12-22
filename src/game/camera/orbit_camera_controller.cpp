#include "orbit_camera_controller.hpp"
#include "engine/graphics/camera_3d.hpp"
#include "engine/core/input/keybinds.hpp"
#include "engine/core/input/keyboard_device.hpp"
#include "engine/core/input/mouse_device.hpp"
#include "engine/core/time.hpp"
#include "engine/core/debug.hpp"
#include "game/camera/base_camera_controller.hpp"

#define CAM_UP        "ocam.w"
#define CAM_DOWN      "ocam.s"
#define CAM_RIGHT     "ocam.d"
#define CAM_LEFT      "ocam.a"
#define CAM_ZOOM_IN   "ocam.zin"
#define CAM_ZOOM_OUT  "ocam.zout"
#define CAM_FAST_MODE "ocam.fast"

using namespace Engine;

namespace Game {

OrbitCameraController::OrbitCameraController(Camera3D &camera)
    : BaseCameraController(camera) {
    SetDefaultKeybinds();
}

void OrbitCameraController::Update() {
    FastMode();
    MoveOrbit();
    Zoom();
}

void OrbitCameraController::SetDefaultKeybinds() {
    if (!keybinds.HasAction(CAM_UP)) {
        keybinds.AddKeyCombination(
            CAM_UP, {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_W}});
        keybinds.AddKeyCombination(
            CAM_UP, {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_UP}});
    }
    if (!keybinds.HasAction(CAM_DOWN)) {
        keybinds.AddKeyCombination(
            CAM_DOWN, {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_S}});
        keybinds.AddKeyCombination(
            CAM_DOWN, {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_DOWN}});
    }
    if (!keybinds.HasAction(CAM_RIGHT)) {
        keybinds.AddKeyCombination(
            CAM_RIGHT, {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_D}});
        keybinds.AddKeyCombination(
            CAM_RIGHT, {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_RIGHT}});
    }
    if (!keybinds.HasAction(CAM_LEFT)) {
        keybinds.AddKeyCombination(
            CAM_LEFT, {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_A}});
        keybinds.AddKeyCombination(
            CAM_LEFT, {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_LEFT}});
    }
    if (!keybinds.HasAction(CAM_ZOOM_IN)) {
        keybinds.AddKeyCombination(
            CAM_ZOOM_IN, {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_E}});
    }
    if (!keybinds.HasAction(CAM_ZOOM_OUT)) {
        keybinds.AddKeyCombination(
            CAM_ZOOM_OUT, {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_Q}});
    }
    if (!keybinds.HasAction(CAM_FAST_MODE)) {
        keybinds.AddKeyCombination(
            CAM_FAST_MODE,
            {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_LEFT_SHIFT}});
        keybinds.AddKeyCombination(
            CAM_FAST_MODE,
            {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_RIGHT_SHIFT}});
    }
}

void OrbitCameraController::MoveOrbit() {
    vec2 move = {0, 0};
    if (keybinds.IsKeyPressed(CAM_UP))
        move.y += axisSpeed.y;
    if (keybinds.IsKeyPressed(CAM_DOWN))
        move.y -= axisSpeed.y;
    if (keybinds.IsKeyPressed(CAM_RIGHT))
        move.x += axisSpeed.x;
    if (keybinds.IsKeyPressed(CAM_LEFT))
        move.x -= axisSpeed.x;
    if (move.x == 0.0f && move.y == 0.0f)
        return;
    if (fastMode)
        move *= fastModeMultiplier;
    vec2 moveDelta = move *  Engine::time.deltaTime;

    // debug.info("Move delta: {%f, %f}", moveDelta.x, moveDelta.y);
    quat vQuaternion = mat4(1);
    quat hQuaternion = mat4(1);
    vec3 camDiff = camera.target - camera.position;
    vec3 camDir = glm::normalize(camDiff);
    if (move.y != 0.0f) {
        vec3 camRight = glm::cross(camera.up, camDir);
        vQuaternion = glm::angleAxis(moveDelta.y, camRight);
    }
    if (move.x != 0.0f) {
        hQuaternion = glm::angleAxis(moveDelta.x, camera.up);
    }
    vec3 localPos = -camDiff;
    localPos = hQuaternion * vQuaternion * localPos;
    camera.position = localPos + camera.target;
}

void OrbitCameraController::Zoom() {
    float zoom = 0.0f;
    if (keybinds.IsKeyPressed(CAM_ZOOM_IN))
        zoom += zoomSpeed;
    if (keybinds.IsKeyPressed(CAM_ZOOM_OUT))
        zoom -= zoomSpeed;

    zoom += mouse.GetScroll().x * zoomSpeed;

    if (zoom == 0.0f)
        return;
    if (fastMode)
        zoom *= fastModeMultiplier;
    float zoomDelta = zoom *  Engine::time.deltaTime;
    vec3 dir = glm::normalize(camera.target - camera.position);
    vec3 pos = camera.position + dir * zoomDelta;
    float dist2 = glm::distance2(camera.target, pos);
    if (dist2 < minZoom * minZoom)
        camera.position = camera.target - dir * minZoom;
    else if (dist2 > maxZoom * maxZoom)
        camera.position = camera.target - dir * maxZoom;
    else
        camera.position = pos;
}

void OrbitCameraController::FastMode() {
    fastMode = keybinds.IsKeyPressed(CAM_FAST_MODE);
}
} // namespace Game