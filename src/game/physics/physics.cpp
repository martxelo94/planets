#include "physics.hpp"
#include "core/json_utility.hpp"
#include "editor/imgui_utility.hpp"
#include "engine/core/debug.hpp"
#include "engine/defines.hpp"
#include "engine/core/game_system_manager.hpp"
#include "engine/core/time.hpp"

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
void Physics::Update() {
    time += Engine::time.deltaTime * timeScale;
}
#if DEBUG_MODE
void Physics::EditorGui() {
    Json::Value jsonObject = ToJson();
    ImguiUtility::Edit("Physics", jsonObject);
    FromJson(jsonObject);
}
#endif

float Physics::ComputeEscapeSpeedSq(float mass, float invRadius) {
    return 2.0f * gravityConstant * mass * invRadius;
}
float Physics::ComputeEscapeSpeed(float mass, float invRadius) {
    return sqrt(ComputeEscapeSpeedSq(mass, invRadius));
}

#pragma region JSON
Json::Value Physics::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(maxVelocity)] = JsonUtility::ToJson(maxVelocity);
    jsonObject[VAR_NAME(gravityConstant)] = JsonUtility::ToJson(gravityConstant);
    jsonObject[VAR_NAME(timeScale)] = JsonUtility::ToJson(timeScale);
    return jsonObject;
}
void Physics::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(maxVelocity)], maxVelocity);
    JsonUtility::FromJson(jsonObject[VAR_NAME(gravityConstant)], gravityConstant);
    JsonUtility::FromJson(jsonObject[VAR_NAME(timeScale)], timeScale);
}
bool Physics::ToFile(const char *path) const {
    Json::Value jsonObject = ToJson();
    return JsonUtility::ToFile(path, jsonObject);
}
bool Physics::FromFile(const char *path) {
    Json::Value jsonObject = JsonUtility::FromFile(path);
    if (jsonObject.isNull())
        return false;
    FromJson(jsonObject);
    return true;
}
#pragma endregion

} // namespace Game