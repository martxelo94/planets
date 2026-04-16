#include "physics.hpp"
#include <json-c/json_object.h>
#include <json-c/json_types.h>

namespace TP {
Physics physics;

float Physics::ComputeEscapeSpeedSq(float mass, float invRadius) {
  return 2.0f * gravityConstant * mass * invRadius;
}

void Physics::Load(json_object *jsonObject, const char *key) {
    
    json_object* jsonEntry = json_object_object_get(jsonObject, key);
    JsonUtility::Load(jsonEntry, "maxVelocity", &maxVelocity);
    JsonUtility::Load(jsonEntry, "gravityConstant", &gravityConstant);
}
void Physics::Save(json_object *jsonObject, const char *key) const {}
} // namespace TP