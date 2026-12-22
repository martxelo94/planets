#include "first_person_camera_controller.hpp"
#include "engine/graphics/camera_3d.hpp"
#include "engine/core/input/keybinds.hpp"
#include "engine/core/input/mouse_device.hpp"
#include "engine/core/input/keyboard_device.hpp"
#include "engine/core/window.hpp"
#include "engine/core/time.hpp"
#include "engine/core/debug.hpp"
#include "engine/math/types.hpp"
#include <cfloat>
#include <glm/geometric.hpp>
#include <glm/gtc/epsilon.hpp>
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
    Zoom();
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
    const float dt =  Engine::time.deltaTime;

    camera.position += velocity * dt;
    camera.target += velocity * dt;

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
        move.x -= axisSpeed.x;
    if (keyboard.Pressed(GLFW_KEY_A))
        move.x += axisSpeed.x;
    if (keyboard.Pressed(GLFW_KEY_W))
        move.z += axisSpeed.z;
    if (keyboard.Pressed(GLFW_KEY_S))
        move.z -= axisSpeed.z;

    if (move.x == 0.0f && move.y == 0.0f && move.z == 0.0f) {
        velocity *= drag;
        return;
    }
    if (fastMode)
        move *= fastModeMultiplier;
    vec3 moveDelta = move * dt;
    vec3 forward = glm::normalize(camera.target - camera.position);
    vec3 up = camera.up;
    vec3 right = glm::cross(up, forward);
    forward *= moveDelta.z;
    up *= moveDelta.y;
    right *= moveDelta.x;
    up.x = up.z = 0;
    forward.y = right.y = 0;
    moveDelta = forward + up + right;

    vec3 dir = glm::normalize(moveDelta);
    float speed = glm::length(velocity);
    velocity = dir * speed;
    velocity += moveDelta;

    if (speed > maxSpeed) {
        velocity = maxSpeed * velocity / speed;
    }
}

void FirstPersonCameraController::Zoom() {
    const vec2 scroll = mouse.GetScroll();
    // no se que eje es...
    float move = scroll.x;
    if (move == 0.0f)
        return;
    float degreesFov = glm::degrees(camera.fovy);
    degreesFov += move * zoomSpeed *  Engine::time.deltaTime;
    degreesFov = glm::clamp(degreesFov, minZoom, maxZoom);
    camera.fovy = glm::radians(degreesFov);
}

void FirstPersonCameraController::FastMode() {
    fastMode = keybinds.IsKeyPressed(CAM_FAST_MODE);
}

void FirstPersonCameraController::LookAt() {
#if 0
    if (!mouse.IsOverWindow())
        return;

    // TODO: GLFW_CURSOR_DISABLE no funciona bien
    // deberia ocultar el cursor y bloquearlo en el centro de la pantalla
    if (!glm::epsilonEqual(glm::length2(mouse.GetDeltaPosition()), 0.0f, FLT_EPSILON)) {
        // const vec2 screenPos = mouse.GetPosition() + mouse.GetDeltaPosition();
        const vec2 screenPos = vec2{window.GetSize()} * 0.5f + mouse.GetDeltaPosition();
        // debug.info("mouse pos (%d,%d)", (int)screenPos.x, (int)screenPos.y);
        vec3 worldPos = camera.ScreenToWorld(screenPos, camera.near);
        camera.target = worldPos;
    }
#endif
    vec2 move = {};
    if (keyboard.Pressed(GLFW_KEY_UP))
        move.y += 1;
    if (keyboard.Pressed(GLFW_KEY_DOWN))
        move.y -= 1;
    if (keyboard.Pressed(GLFW_KEY_RIGHT))
        move.x += 1;
    if (keyboard.Pressed(GLFW_KEY_LEFT))
        move.x -= 1;
    if (glm::epsilonEqual(glm::length2(move), 0.0f, FLT_EPSILON))
        return;
    move.y *= axisSpeed.y *  Engine::time.deltaTime;
    move.x *= axisSpeed.x *  Engine::time.deltaTime;
    const float CAM_ROTATION_MAGIC_NUM = 3;
    move *= CAM_ROTATION_MAGIC_NUM;
    move = glm::radians(move);
    vec3 forward = glm::normalize(camera.target - camera.position);
    vec3 right = glm::normalize(glm::cross(forward, camera.up));
    forward = glm::rotate(move.y, right) * vec4{forward, 1.0f};
    forward = glm::rotate(-move.x, camera.up) * vec4{forward, 1.0};
    camera.target = camera.position + forward;
}
} // namespace Game