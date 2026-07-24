
#include <stdexcept>

#include "scene_manager.hpp"
#include "scene.hpp"
#include "debug.hpp"
#include "defines.hpp"

#if HOT_RELOAD
#include "input/keyboard_device.hpp"
#endif

#define JSON_PATH "json/scenes/scene_manager.json"

namespace Engine {

// SceneManager sceneManager; // Substituido por Singleton

SceneManager &SceneManager::Instance() {
    static SceneManager instance;
    return instance;
}

void SceneManager::Init() {
    FromFile(ResourcesPath(JSON_PATH).c_str());
    InitScene();
}

void SceneManager::Free() {
    FreeScene();
    ToFile(ResourcesPath(JSON_PATH).c_str());
}

void SceneManager::Update() {
    if (currentScene == nullptr)
        return;
#if HOT_RELOAD
    if (keyboard.Mod(GLFW_MOD_CONTROL) && keyboard.Triggered(GLFW_KEY_R)) {
        debug.info("HOT RELOAD");
        currentScene->Free();
        currentScene->Init();
    }
#endif
    currentScene->Update();
}

void SceneManager::Draw() {
    if (currentScene == nullptr)
        return;
    currentScene->Draw();
}
#if !NDEBUG
void SceneManager::EditorGui() {
    if (currentScene == nullptr)
        return;
    currentScene->EditorGui();
}
#endif
void SceneManager::SetCurrentScene(const std::string &sceneName) {
    if (sceneName == currentSceneName)
        return;
    FreeScene();
    currentSceneName = sceneName;
    InitScene();
}
bool SceneManager::AddSceneCreator(const std::string &key, CreateSceneFn fn) {
    const auto result = sceneCreatorMap.insert({key, fn});
    if (!result.second) {
        printf("Scene with name '%s' could not be added to SceneManager", key.c_str());
    }
    return result.second;
}
void SceneManager::InitScene() {
    try {
        CreateSceneFn fn = sceneCreatorMap.at(currentSceneName);
        currentScene = fn();
        currentScene->Init();
    } catch (const std::out_of_range &ex) {
        debug.warning("[%s] Scene with name '%s' not found", __FUNCTION__, currentSceneName.c_str());
    }
}
void SceneManager::FreeScene() {
    if (currentScene == nullptr)
        return;
    currentScene->Free();
    delete currentScene;
    currentScene = nullptr;
}

bool SceneManager::ToFile(const char *path) const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(currentSceneName)] = JsonUtility::ToJson(currentSceneName);
    return JsonUtility::ToFile(path, jsonObject);
}
bool SceneManager::FromFile(const char *path) {
    Json::Value jsonObject = JsonUtility::FromFile(path);
    if (jsonObject.isNull())
        return false;
    JsonUtility::FromJson(jsonObject[VAR_NAME(currentSceneName)], currentSceneName);
    return true;
}
} // namespace Engine