#include "scene_manager.hpp"
#include <algorithm>
// GAME SCENES
#include "engine/core/debug.hpp"
#include "game/scenes/delaunay_data_generation_scene.hpp"
#include "game/scenes/star_system_scene.hpp"

#define JSON_PATH "json/scenes/scene_manager.json"

namespace Engine {

SceneManager sceneManager;

SceneManager::SceneManager() 
{
    availableScenes = {false, false, true, false, false, true};
    sceneNames = {VAR_NAME(NONE), VAR_NAME(MAIN_MENU),
                  VAR_NAME(STAR_SYSTEM), VAR_NAME(PLANET),
                  VAR_NAME(GALAXY), VAR_NAME(DELAUNAY_DATA_GENERATION)};
}

void SceneManager::Init() {
    FromFile(ResourcesPath(JSON_PATH).c_str());
    SelectScene();
}

void SceneManager::Free() {
    FreeScene();
    ToFile(ResourcesPath(JSON_PATH).c_str());
}

void SceneManager::Update() {
    if (currentScene == nullptr)
        return;
    currentScene->Update();
}

void SceneManager::Draw() {
    if (currentScene == nullptr)
        return;
    currentScene->Draw();
}

void SceneManager::DrawGui() {
    if (currentScene != nullptr)
        currentScene->DrawGui();

    // if (GuiDropdownBox(Rectangle{10, 10, 140, 24},
    //                    TextJoin(sceneNames.data(), sceneNames.size(), ";"),
    //                    &dropdownIndex, dropdownEditMode)) {
    //   dropdownEditMode = !dropdownEditMode;
    //   if (!dropdownEditMode) {

    //     SelectScene();
    //     //   dropdownIndex = currentSceneType + 1;
    //   }
    // }
}
void SceneManager::SetCurrentScene(Scene *scene) {
    currentScene = scene;
}
void SceneManager::FreeScene() {
    if (currentScene == nullptr)
        return;
    currentScene->Free();
    delete currentScene;
    currentScene = nullptr;
}
void SceneManager::SelectScene() {
    dropdownIndex = std::clamp(dropdownIndex, 0, (int)SceneType::COUNT);
    currentSceneType = (SceneType)(dropdownIndex - 1);
    //   currentSceneType = GetNextAvailableSceneIndex();
    if (currentSceneType == prevSceneType)
        return;
    FreeScene();
    switch (currentSceneType) {
    case MAIN_MENU:

        break;
    case STAR_SYSTEM:
        currentScene = new Game::StarSystemScene();
        break;
    case PLANET:

        break;
    case GALAXY:

        break;
    case DELAUNAY_DATA_GENERATION:
        currentScene = new Game::DelaunayDataGenerationScene();
        break;
    default:
        break;
    }
    prevSceneType = currentSceneType;
    if (currentScene)
        currentScene->Init();
}

SceneManager::SceneType SceneManager::GetNextAvailableSceneIndex() const {
    for (int i = currentSceneType; i < currentSceneType + SceneType::COUNT; ++i) {
        int index = (i + 1) % (SceneType::COUNT + 1);
        if (availableScenes[index])
            return (SceneType)(index - 1);
    }
    return SceneType::NONE;
}
bool SceneManager::ToFile(const char *path) const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(dropdownIndex)] = JsonUtility::ToJson(dropdownIndex);
    return JsonUtility::ToFile(path, jsonObject);
}
bool SceneManager::FromFile(const char *path) {
    Json::Value jsonObject = JsonUtility::FromFile(path);
    if (jsonObject.isNull())
        return false;
    JsonUtility::FromJson(jsonObject[VAR_NAME(dropdownIndex)], dropdownIndex);
    return true;
}
} // namespace Engine