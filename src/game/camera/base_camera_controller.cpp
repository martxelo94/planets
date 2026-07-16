#include "base_camera_controller.hpp"
#include "engine/graphics/camera_3d.hpp"
#include "engine/defines.hpp"

using namespace Engine;

namespace Game{
    BaseCameraController::BaseCameraController(Camera3D &camera) : camera(camera) {
}

Json::Value BaseCameraController::ToJson() const {
  Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(maxSpeed)] = JsonUtility::ToJson(maxSpeed);
      jsonObject[VAR_NAME(drag)] = JsonUtility::ToJson(drag);
  jsonObject[VAR_NAME(axisSpeed)] = JsonUtility::ToJson(axisSpeed);
  jsonObject[VAR_NAME(zoomSpeed)] = JsonUtility::ToJson(zoomSpeed);
  jsonObject[VAR_NAME(minZoom)] = JsonUtility::ToJson(minZoom);
  jsonObject[VAR_NAME(maxZoom)] = JsonUtility::ToJson(maxZoom);
  jsonObject[VAR_NAME(fastModeMultiplier)] =
      JsonUtility::ToJson(fastModeMultiplier);
  return jsonObject;
}
void BaseCameraController::FromJson(const Json::Value &jsonObject) {
  JsonUtility::FromJson(jsonObject[VAR_NAME(maxSpeed)], maxSpeed);
  JsonUtility::FromJson(jsonObject[VAR_NAME(drag)], drag);
  JsonUtility::FromJson(jsonObject[VAR_NAME(axisSpeed)], axisSpeed);
  JsonUtility::FromJson(jsonObject[VAR_NAME(zoomSpeed)], zoomSpeed);
  JsonUtility::FromJson(jsonObject[VAR_NAME(minZoom)], minZoom);
  JsonUtility::FromJson(jsonObject[VAR_NAME(maxZoom)], maxZoom);
  JsonUtility::FromJson(jsonObject[VAR_NAME(fastModeMultiplier)],
                        fastModeMultiplier);
}

}