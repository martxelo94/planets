#include "camera_controller.hpp"
#include <json/value.h>

namespace TP {

CameraController::CameraController(Camera &camera) : camera(camera) {
  // TODO: implement me
}

void CameraController::Update() {
  // TODO: implement me
}

Json ::Value CameraController ::ToJson() const {
  Json ::Value jsonObject = Json::Value(Json::objectValue);
  jsonObject[VAR_NAME(orbitAxisSpeed)] = JsonUtility::ToJson(orbitAxisSpeed);
  jsonObject[VAR_NAME(zoomSpeed)]= JsonUtility::ToJson(zoomSpeed);
  jsonObject[VAR_NAME(minZoom)]= JsonUtility::ToJson(minZoom);
  jsonObject[VAR_NAME(maxZoom)]= JsonUtility::ToJson(maxZoom);
  jsonObject[VAR_NAME(fastModeMultiplier)]= JsonUtility::ToJson(fastModeMultiplier);
  return jsonObject;
}
void CameraController ::FromJson(const Json ::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(orbitAxisSpeed)], &orbitAxisSpeed);
    JsonUtility::FromJson(jsonObject[VAR_NAME(zoomSpeed)], &zoomSpeed);
    JsonUtility::FromJson(jsonObject[VAR_NAME(minZoom)], &minZoom);
    JsonUtility::FromJson(jsonObject[VAR_NAME(maxZoom)], &maxZoom);
    JsonUtility::FromJson(jsonObject[VAR_NAME(fastModeMultiplier)], &fastModeMultiplier);
}
} // namespace TP