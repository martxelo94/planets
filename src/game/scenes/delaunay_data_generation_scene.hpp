#ifndef DELAUNAY_DATA_GENERATION_SCENE_HPP
#define DELAUNAY_DATA_GENERATION_SCENE_HPP

#include "engine/defines.hpp"
#include "game/generator/point_sphere_simulation.hpp"
#include "game/camera/camera_controller.hpp"
#include "scene.hpp"
#include <string>

namespace Game {

class DelaunayDataGenerationScene : public Scene {
  PointSphereSimulation pointSphereSimulation;
  Camera3D camera;
  CameraController cameraController = CameraController(camera);
  int maxAcceptableTileNeighbors = 8;
  int currentPoints = -1;
  int minPoints;
  int maxPoints;
  int step = 1;
  bool startOnPlay = false;
  bool saveResults = true;
  bool repeatSimulationForFailedPoints = true;

  const std::string jsonPath = RESOURCES_PATH"json/scenes/delaunay_data_generation_scene.json";
  #pragma region Scene
public:
  void Initialize() override;
  void Free() override;
  void Update() override;
  void Draw() override;
  void DrawGui(const Rectangle& rect) override;
#pragma endregion

#pragma region METHODS
private:
  void StartToSimulateAll();
  void OnSimulateAllStop();
  void StartToSimulateCurrent();
  void OnSimulateCurrentStop();
  bool GeneratePlanetPointData();
  void RemakeAllTriangulations();
#pragma endregion
public:
  JSON_FILE_IO_DECL(DelaunayDataGenerationScene)
};
} // namespace TP

#endif