#include "scene_manager.hpp"
#include "../definitions.h"
#include "../graphics/raygui.h"

// SCENES
#include "delaunay_data_generation_scene.hpp"
#include "star_system_scene.hpp"

namespace TP {

SceneManager::SceneManager() {
  availableScenes = {false, false, true, false, false, true};
  sceneNames = {VAR_NAME(NONE),        VAR_NAME(MAIN_MENU),
                VAR_NAME(STAR_SYSTEM), VAR_NAME(PLANET),
                VAR_NAME(GALAXY),      VAR_NAME(DELAUNAY_DATA_GENERATION)};
}

void SceneManager::Initialize() { SelectScene(); }

void SceneManager::Free() {
  if (currentScene == nullptr)
    return;
  currentScene->Free();
  delete currentScene;
  currentScene = nullptr;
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

void SceneManager::DrawGui(const Rectangle &rect) {
  if (currentScene != nullptr)
    currentScene->DrawGui(rect);

  if (GuiDropdownBox(Rectangle{10, 10, 140, 24},
                     TextJoin(sceneNames.data(), sceneNames.size(), ";"),
                     &dropdownIndex, dropdownEditMode)) {
    dropdownEditMode = !dropdownEditMode;
    if (!dropdownEditMode) {
      currentSceneType = (SceneType)(dropdownIndex - 1);
      SelectScene();
    //   dropdownIndex = currentSceneType + 1;
    }
  }
}

void SceneManager::SelectScene() {
//   currentSceneType = GetNextAvailableSceneIndex();
  if (currentSceneType == prevSceneType)
    return;
  Free();
  switch (currentSceneType) {
  case MAIN_MENU:

    break;
  case STAR_SYSTEM:
    currentScene = new StarSystemScene();
    break;
  case PLANET:

    break;
  case GALAXY:

    break;
  case DELAUNAY_DATA_GENERATION:
    currentScene = new DelaunayDataGenerationScene();
    break;
  default:
    break;
  }
  prevSceneType = currentSceneType;
  if (currentScene)
    currentScene->Initialize();
}

SceneManager::SceneType SceneManager::GetNextAvailableSceneIndex() const {
  for (int i = currentSceneType; i < currentSceneType + SceneType::COUNT; ++i) {
    int index = (i + 1) % (SceneType::COUNT + 1);
    if (availableScenes[index])
      return (SceneType)(index - 1);
  }
  return SceneType::NONE;
}
} // namespace TP