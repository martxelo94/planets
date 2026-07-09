#include "first_person_camera_controller.hpp"
#include "engine/graphics/camera_3d.hpp"
#include "engine/core/input/keybinds.hpp"
#include "engine/core/input/mouse_device.hpp"
#include "engine/core/input/keyboard_device.hpp"
#include "engine/core/time.hpp"
#include "engine/core/window.hpp"
#include <glm/trigonometric.hpp>

#define CAM_FORWARD "fpcam.w"
#define CAM_BACK    "fpcam.s"
#define CAM_RIGHT   "fpcam.d"
#define CAM_LEFT    "fpcam.a"
#define CAM_UP      "fpcam.e"
#define CAM_DOWN    "fpcam.q"
// #define CAM_ZOOM_IN "fpcam.zin"
// #define CAM_ZOOM_OUT "fpcam.zout"
#define CAM_FAST_MODE "fpcam.fast"

using namespace Engine;

namespace Game {

FirstPersonCameraController::FirstPersonCameraController(Engine::Camera3D &camera)
    : BaseCameraController(camera) {
    SetDefaultKeybinds();
}

void FirstPersonCameraController::Update() {
    FastMode();
    LookAt();
    Move();
    // Zoom();
}

void FirstPersonCameraController::SetDefaultKeybinds() {
    if (!keybinds.HasAction(CAM_FORWARD)) {
        keybinds.AddKeyCombination(
            CAM_FORWARD, {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_W}});
        keybinds.AddKeyCombination(
            CAM_FORWARD, {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_UP}});
    }
    if (!keybinds.HasAction(CAM_BACK)) {
        keybinds.AddKeyCombination(
            CAM_BACK, {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_S}});
        keybinds.AddKeyCombination(
            CAM_BACK, {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_DOWN}});
    }
    if (!keybinds.HasAction(CAM_UP)) {
        keybinds.AddKeyCombination(
            CAM_UP, {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_E}});
        // keybinds.AddKeyCombination(
        //     CAM_UP, {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_UP}});
    }
    if (!keybinds.HasAction(CAM_DOWN)) {
        keybinds.AddKeyCombination(
            CAM_DOWN, {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_Q}});
        // keybinds.AddKeyCombination(
        //     CAM_DOWN, {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_DOWN}});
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
    //   if (!keybinds.HasAction(CAM_ZOOM_IN)) {
    //     keybinds.AddKeyCombination(
    //         CAM_ZOOM_IN, {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_E}});
    //   }
    //   if (!keybinds.HasAction(CAM_ZOOM_OUT)) {
    //     keybinds.AddKeyCombination(
    //         CAM_ZOOM_OUT, {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_Q}});
    //   }
    if (!keybinds.HasAction(CAM_FAST_MODE)) {
        keybinds.AddKeyCombination(
            CAM_FAST_MODE,
            {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_LEFT_SHIFT}});
        keybinds.AddKeyCombination(
            CAM_FAST_MODE,
            {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_RIGHT_SHIFT}});
    }
}

void FirstPersonCameraController::Move() {
    vec3 move = {0, 0, 0};
    // if (keybinds.IsKeyDown(CAM_UP))
    //     move.y += axisSpeed.y;
    // if (keybinds.IsKeyDown(CAM_DOWN))
    //     move.y -= axisSpeed.y;
    // if (keybinds.IsKeyDown(CAM_RIGHT))
    //     move.x += axisSpeed.x;
    // if (keybinds.IsKeyDown(CAM_LEFT))
    //     move.x -= axisSpeed.x;
    // if (keybinds.IsKeyDown(CAM_FORWARD))
    //     move.z += axisSpeed.z;
    // if (keybinds.IsKeyDown(CAM_BACK))
    //     move.z -= axisSpeed.z;

// Keyboard directamente
    if (keyboard.Pressed(GLFW_KEY_E))
        move.y += axisSpeed.y;
    if (keyboard.Pressed(GLFW_KEY_Q))
        move.y -= axisSpeed.y;
    if (keyboard.Pressed(GLFW_KEY_D))
        move.x += axisSpeed.x;
    if (keyboard.Pressed(GLFW_KEY_A))
        move.x -= axisSpeed.x;
    if (keyboard.Pressed(GLFW_KEY_W))
        move.z += axisSpeed.z;
    if (keyboard.Pressed(GLFW_KEY_S))
        move.z -= axisSpeed.z;


    if (move.x == 0.0f && move.y == 0.0f && move.z == 0.0f)
        return;
    if (fastMode)
        move *= fastModeMultiplier;
    vec3 moveDelta = move * Engine::time.deltaTime;
    vec3 forward = glm::normalize(camera.target - camera.position);
    vec3 up = camera.up;
    vec3 right = glm::cross(up, forward);
    forward *= moveDelta.z;
    up *= moveDelta.y;
    right *= moveDelta.x;
    moveDelta = forward + up + right;
    camera.position += moveDelta;
    camera.target += moveDelta;
}

void FirstPersonCameraController::Zoom() {
    const vec2 scroll = mouse.GetScroll();
    // no se que eje es...
    float move = scroll.x;
    if (move == 0.0f)
        return;
    float degreesFov = glm::degrees(camera.fovy);
    degreesFov += move * zoomSpeed * Engine::time.deltaTime;
    degreesFov = glm::clamp(degreesFov, minZoom, maxZoom);
    camera.fovy = glm::radians(degreesFov);
}

void FirstPersonCameraController::FastMode() {
    fastMode = keybinds.IsKeyDown(CAM_FAST_MODE);
}

void FirstPersonCameraController::LookAt() {
    if(!mouse.IsOverWindow()) return;
    const vec2 screenPos = mouse.GetPosition();
    vec3 ndcPos = window.WindowToNdc() * vec3{screenPos, 1};
    vec3 worldPos = camera.NdcToWorld(ndcPos);
    // mat4 projInverse = glm::inverse(camera.PerspectiveProjection());
    // const vec4 viewPos = projInverse * vec4{ndcPos, 1};
    // const vec4 ndcPos = window.WindowToNdc() * vec3{screenPos, 1.0f};
    // const vec4 ndcPos = glm::inverse(window.Projection()) * vec4{screenPos, 1.0f, 1.0f};
    // const vec4 worldPos = glm::inverse(camera.View()) * viewPos;
    camera.target = worldPos;
}
} // namespace Game