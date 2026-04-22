#include "physics.hpp"
#include "../definitions.h"
#include <json-c/json_object.h>
#include <json-c/json_types.h>
#include <raymath.h>

namespace TP {
Physics physics;

float Physics::ComputeEscapeSpeedSq(float mass, float invRadius) {
  return 2.0f * gravityConstant * mass * invRadius;
}
float Physics::ComputeEscapeSpeed(float mass, float invRadius) {
  return sqrt(ComputeEscapeSpeed(mass, invRadius));
}
bool Physics ::FromFile(const char *path) {
  json_object *jsonObject = JsonUtility::FromFile(path);
  if (jsonObject != NULL) {
    JsonUtility::FromJson(jsonObject, VAR_NAME(maxVelocity), &maxVelocity);
    JsonUtility::FromJson(jsonObject, VAR_NAME(gravityConstant), &gravityConstant);
  }
  json_object_put(jsonObject);
  return jsonObject != NULL;
}
bool Physics ::ToFile(const char *path) const {
  json_object *jsonObject = json_object_new_object();
  JsonUtility::ToJson(jsonObject, VAR_NAME(maxVelocity), maxVelocity);
  JsonUtility::ToJson(jsonObject, VAR_NAME(gravityConstant), gravityConstant);
  bool success = JsonUtility::ToFile(path, jsonObject);
  json_object_put(jsonObject);
  return success;
}


} // namespace TP