#include "physics.hpp"
#include "engine/core/debug.hpp"
#include "engine/defines.hpp"
#include "engine/core/game_system_manager.hpp"

using namespace Engine;

#define JSON_PATH "json/singleton/physics.json"

namespace Game {
Physics physics;

ADD_GAME_SYSTEM(physics)

void Physics::Init() {
    FromFile(ResourcesPath(JSON_PATH).c_str());
}
void Physics::Free() {
    ToFile(ResourcesPath(JSON_PATH).c_str());
}
float Physics::ComputeEscapeSpeedSq(float mass, float invRadius) {
    return 2.0f * gravityConstant * mass * invRadius;
}
float Physics::ComputeEscapeSpeed(float mass, float invRadius) {
    return sqrt(ComputeEscapeSpeedSq(mass, invRadius));
}
bool Physics::FromFile(const char *path) {
    Json::Value jsonObject = JsonUtility::FromFile(path);
    if (jsonObject.isNull())
        return false;
    JsonUtility::FromJson(jsonObject[VAR_NAME(maxVelocity)], maxVelocity);
    JsonUtility::FromJson(jsonObject[VAR_NAME(gravityConstant)],
                          gravityConstant);
    return true;
}
bool Physics::ToFile(const char *path) const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(maxVelocity)] = JsonUtility::ToJson(maxVelocity);
    jsonObject[VAR_NAME(gravityConstant)] = JsonUtility::ToJson(gravityConstant);
    return JsonUtility::ToFile(path, jsonObject);
}

} // namespace Game