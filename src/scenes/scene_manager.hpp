#ifndef SCENE_MANAGER_HPP
#define SCENE_MANAGER_HPP

#include "scene.hpp"
#include <string>
#include <vector>

namespace TP {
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
  void SelectScene();
  SceneType GetNextAvailableSceneIndex() const;
};
} // namespace TP

#endif