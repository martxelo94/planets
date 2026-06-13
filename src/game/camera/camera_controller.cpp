#include "camera_controller.hpp"
#include "engine/core/input/keybinds.hpp"
#include <json/value.h>
#include <raylib.h>
#include <raymath.h>

namespace TP {

CameraController::CameraController(Camera &camera) : camera(camera) {
  SetDefaultKeybinds();
}

void CameraController::Update() {
  FastMode();
  MoveOrbit();
  Zoom();
}

void CameraController::SetDefaultKeybinds() {
  if (!keybinds.HasAction(CAM_UP)) {
    keybinds.AddKeyCombination(CAM_UP,
                               {{Keybinds::InputDevice::KEYBOARD, KEY_W}});
    keybinds.AddKeyCombination(CAM_UP,
                               {{Keybinds::InputDevice::KEYBOARD, KEY_UP}});
  }
  if (!keybinds.HasAction(CAM_DOWN)) {
    keybinds.AddKeyCombination(CAM_DOWN,
                               {{Keybinds::InputDevice::KEYBOARD, KEY_S}});
    keybinds.AddKeyCombination(CAM_DOWN,
                               {{Keybinds::InputDevice::KEYBOARD, KEY_DOWN}});
  }
  if (!keybinds.HasAction(CAM_RIGHT)) {
    keybinds.AddKeyCombination(CAM_RIGHT,
                               {{Keybinds::InputDevice::KEYBOARD, KEY_D}});
    keybinds.AddKeyCombination(CAM_RIGHT,
                               {{Keybinds::InputDevice::KEYBOARD, KEY_RIGHT}});
  }
  if (!keybinds.HasAction(CAM_LEFT)) {
    keybinds.AddKeyCombination(CAM_LEFT,
                               {{Keybinds::InputDevice::KEYBOARD, KEY_A}});
    keybinds.AddKeyCombination(CAM_LEFT,
                               {{Keybinds::InputDevice::KEYBOARD, KEY_LEFT}});
  }
  if (!keybinds.HasAction(CAM_ZOOM_IN)) {
    keybinds.AddKeyCombination(CAM_ZOOM_IN,
                               {{Keybinds::InputDevice::KEYBOARD, KEY_E}});
  }
  if (!keybinds.HasAction(CAM_ZOOM_OUT)) {
    keybinds.AddKeyCombination(CAM_ZOOM_OUT,
                               {{Keybinds::InputDevice::KEYBOARD, KEY_Q}});
  }
  if (!keybinds.HasAction(CAM_FAST_MODE)) {
    keybinds.AddKeyCombination(
        CAM_FAST_MODE, {{Keybinds::InputDevice::KEYBOARD, KEY_LEFT_SHIFT}});
    keybinds.AddKeyCombination(
        CAM_FAST_MODE, {{Keybinds::InputDevice::KEYBOARD, KEY_RIGHT_SHIFT}});
  }
}

void CameraController::MoveOrbit() {
  Vector2 move = {0, 0};
  if (keybinds.IsKeyDown(CAM_UP))
    move.y += orbitAxisSpeed.y;
  if (keybinds.IsKeyDown(CAM_DOWN))
    move.y -= orbitAxisSpeed.y;
  if (keybinds.IsKeyDown(CAM_RIGHT))
    move.x += orbitAxisSpeed.x;
  if (keybinds.IsKeyDown(CAM_LEFT))
    move.x -= orbitAxisSpeed.x;
  if (move.x == 0.0f && move.y == 0.0f)
    return;
  if (fastMode)
    move *= fastModeMultiplier;
  Vector2 moveDelta = move * GetFrameTime();
  // TraceLog(LOG_INFO, "cam move: {%f,%f}", move.x, move.y);
  Quaternion vQuaternion = QuaternionIdentity();
  Quaternion hQuaternion = QuaternionIdentity();
  if (move.y != 0.0f) {
    Vector3 camRight =
        Vector3CrossProduct(camera.up, camera.target - camera.position);
    vQuaternion = QuaternionFromAxisAngle(camRight, moveDelta.y);
  }
  if (move.x != 0.0f) {
    hQuaternion = QuaternionFromAxisAngle(camera.up, moveDelta.x);
  }
  Vector3 localPos = camera.position - camera.target;
  localPos = Vector3RotateByQuaternion(
      localPos, QuaternionMultiply(hQuaternion, vQuaternion));
  camera.position = localPos + camera.target;
  /*alternativa:*/ // camera.position =
                   // Vector3RotateByQuaternion(camera.position,
                   // QuaternionFromEuler(move.y, move.x, 0.0f));
}

void CameraController::Zoom() {
  float zoom = 0.0f;
  if (keybinds.IsKeyDown(CAM_ZOOM_IN))
    zoom += zoomSpeed;
  if (keybinds.IsKeyDown(CAM_ZOOM_OUT))
    zoom -= zoomSpeed;
  if (zoom == 0.0f)
    return;
  if (fastMode)
    zoom *= fastModeMultiplier;
  float zoomDelta = zoom * GetFrameTime();
  Vector3 dir = Vector3Normalize(camera.target - camera.position);
  Vector3 pos = camera.position + dir * zoomDelta;
  float dist2 = Vector3DistanceSqr(camera.target, pos);
  if (dist2 < minZoom * minZoom)
    camera.position = camera.target - dir * minZoom;
  else if (dist2 > maxZoom * maxZoom)
    camera.position = camera.target - dir * maxZoom;
  else
    camera.position = pos;
}

void CameraController::FastMode() {
  fastMode = keybinds.IsKeyDown(CAM_FAST_MODE);
}
Json ::Value CameraController ::ToJson() const {
  Json ::Value jsonObject = Json::Value(Json::objectValue);
  jsonObject[VAR_NAME(orbitAxisSpeed)] = JsonUtility::ToJson(orbitAxisSpeed);
  jsonObject[VAR_NAME(zoomSpeed)] = JsonUtility::ToJson(zoomSpeed);
  jsonObject[VAR_NAME(minZoom)] = JsonUtility::ToJson(minZoom);
  jsonObject[VAR_NAME(maxZoom)] = JsonUtility::ToJson(maxZoom);
  jsonObject[VAR_NAME(fastModeMultiplier)] =
      JsonUtility::ToJson(fastModeMultiplier);
  return jsonObject;
}
void CameraController ::FromJson(const Json ::Value &jsonObject) {
  JsonUtility::FromJson(jsonObject[VAR_NAME(orbitAxisSpeed)], &orbitAxisSpeed);
  JsonUtility::FromJson(jsonObject[VAR_NAME(zoomSpeed)], &zoomSpeed);
  JsonUtility::FromJson(jsonObject[VAR_NAME(minZoom)], &minZoom);
  JsonUtility::FromJson(jsonObject[VAR_NAME(maxZoom)], &maxZoom);
  JsonUtility::FromJson(jsonObject[VAR_NAME(fastModeMultiplier)],
                        &fastModeMultiplier);
}

} // namespace TP