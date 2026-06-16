#ifndef SCENE_MANAGER_HPP
#define SCENE_MANAGER_HPP

#include "engine/core/json_utility.hpp"
#include "engine/defines.hpp"
#include "scene.hpp"
#include <string>
#include <vector>

namespace Game {
class SceneManager : public Scene {

  enum {
    NONE = -1,
    MAIN_MENU,
    STAR_SYSTEM,
    PLANET,
    GALAXY,
    DELAUNAY_DATA_GENERATION,
    COUNT
  } typedef SceneType;

  SceneType prevSceneType = NONE;
  SceneType currentSceneType = MAIN_MENU;

  std::vector<bool> availableScenes;
  std::vector<const char *> sceneNames;
  Scene *currentScene = nullptr;

  // dropdown
  int dropdownIndex = 0;
  bool dropdownEditMode = false;

  const std::string jsonPath = RESOURCES_PATH "json/scenes/scene_manager.json";

#pragma region Scene
public:
  SceneManager();

  void Initialize() override;
  void Free() override;
  void Update() override;
  void Draw() override;
  void DrawGui(const Rectangle &rect) override;
#pragma endregion
private:
  void FreeScene();
  void SelectScene();
  SceneType GetNextAvailableSceneIndex() const;

  JSON_FILE_IO_DECL(SceneManager);
};
} // namespace Game

#endif