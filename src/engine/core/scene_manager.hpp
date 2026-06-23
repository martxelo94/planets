#ifndef SCENE_MANAGER_HPP
#define SCENE_MANAGER_HPP

#include "json_utility.hpp"
#include "engine/defines.hpp"
#include "scene.hpp"
#include <string>
#include <vector>

namespace Engine {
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

  void Init() override;
  void Free() override;
  void Update() override;
  void Draw() override;
  void DrawGui() override;
  void SetCurrentScene(Scene* scene);
#pragma endregion
private:
  void FreeScene();
  void SelectScene();
  SceneType GetNextAvailableSceneIndex() const;

  JSON_FILE_IO_DECL(SceneManager);
};
extern SceneManager sceneManager;
} // namespace Game

#endif