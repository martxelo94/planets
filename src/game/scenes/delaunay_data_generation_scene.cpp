#include "delaunay_data_generation_scene.hpp"
#include "engine/core/definitions.h"
#include "game/generator/spherical_delaunay.hpp"
#include "engine/graphics/raygui.h"
#include <functional>
#include <json/value.h>
#include <raylib.h>

namespace TP {

#pragma region SCENE
void DelaunayDataGenerationScene::Initialize() {

  // DEFAULT CAMERA
  camera.fovy = 45;
  camera.position = {0, 10, -10};
  camera.up = {0, 1, 0};

  FromFile(jsonPath.c_str());

  currentPoints = minPoints;

  pointSphereSimulation.Initialize();

  if (startOnPlay)
    StartToSimulateAll();
}

void DelaunayDataGenerationScene::Free() { ToFile(jsonPath.c_str()); }

void DelaunayDataGenerationScene::Update() {
  pointSphereSimulation.Update();
  cameraController.Update();
}

void DelaunayDataGenerationScene::Draw() {
  BeginMode3D(camera);
  {
    pointSphereSimulation.Draw();
    DrawGrid(100, 1);
  }
  EndMode3D();
}

void DelaunayDataGenerationScene::DrawGui(const Rectangle &rect) {
  const float h = 20;
  Rectangle r = {rect.x, rect.y, rect.width, h};
  DrawRectangle(r.x, r.y, r.width, r.height * 4, BLUE);
  if (GuiButton(r, "Save JSON")) {
    ToFile(jsonPath.c_str());
  }
  r.y += h;
  if (GuiButton(r, "Load JSON")) {
    FromFile(jsonPath.c_str());
  }
  r.y += h;
  if (GuiButton(r, "Start Simulation")) {
    pointSphereSimulation.enableUpdate = true;
    StartToSimulateAll();
  }
  r.y += h;
  GuiLabel(r, TextFormat("Current Points: %i", currentPoints));
  r.y += h;
  r.height = h * 4;
  pointSphereSimulation.DrawGui(r);
  r.y += h * 4;
  r.height = h;
}
#pragma endregion

#pragma region METHODS
void DelaunayDataGenerationScene::StartToSimulateAll() {
  if (currentPoints > maxPoints) {
    TraceLog(LOG_INFO, "Simulation set (%i,%i) FINISHED", minPoints, maxPoints);
    return;
  }
  pointSphereSimulation.pointCount = currentPoints;
  pointSphereSimulation.onSimulationStop =
      std::bind(&DelaunayDataGenerationScene::OnSimulateAllStop, this);
  pointSphereSimulation.StartSimulation();
}
void DelaunayDataGenerationScene::OnSimulateAllStop() {
  pointSphereSimulation.onSimulationStop = nullptr;
  bool success = GeneratePlanetPointData();
  TraceLog(LOG_INFO, "Sphere triangulation with %i points finished. %s",
           pointSphereSimulation.pointCount, success ? "SUCCESS" : "FAILED");
  if (success || !repeatSimulationForFailedPoints)
    currentPoints += step;
  StartToSimulateAll();
}

void DelaunayDataGenerationScene::StartToSimulateCurrent() {
  pointSphereSimulation.pointCount = currentPoints;
  pointSphereSimulation.onSimulationStop =
      std::bind(&DelaunayDataGenerationScene::OnSimulateCurrentStop, this);
  pointSphereSimulation.StartSimulation();
}

void DelaunayDataGenerationScene::OnSimulateCurrentStop() {
  pointSphereSimulation.onSimulationStop = nullptr;
  bool success = GeneratePlanetPointData();
  TraceLog(LOG_INFO, "Sphere triangulation with %i points finished. %s",
           pointSphereSimulation.pointCount, success ? "SUCCESS" : "FAILED");
  if (!success && repeatSimulationForFailedPoints)
    StartToSimulateCurrent();
}

bool DelaunayDataGenerationScene::GeneratePlanetPointData() {
  if (saveResults)
    pointSphereSimulation.ToFile();
  SphericalDelaunay delaunay = SphericalDelaunay(pointSphereSimulation.points);

  if (!delaunay.Incremental()) {
    TraceLog(LOG_ERROR, "Failed Delaunay triangulation at %i points!",
             pointSphereSimulation.pointCount);
    return false;
  }
  for (int i = 0; i < delaunay.GetData().edges.size(); ++i) {
    if (delaunay.GetData().edges[i].size() > maxAcceptableTileNeighbors) {
      TraceLog(LOG_ERROR,
               "Triangulation with %i discarded: %i neighbors at point %i",
               pointSphereSimulation.pointCount,
               delaunay.GetData().edges[i].size(), i);
      return false;
    }
  }
  if (saveResults)
    delaunay.ToFile();
  // TODO: set debug planet to show final visuals
  return true;
}

void DelaunayDataGenerationScene::RemakeAllTriangulations() {
  for (int i = minPoints; i <= maxPoints; i += step) {
    bool success = pointSphereSimulation.FromFile(i);
    if (success)
      continue;
    const std::vector<Vector3> &points = pointSphereSimulation.points;
    SphericalDelaunay delaunay = SphericalDelaunay(points);
    if (delaunay.Incremental()) {
      TraceLog(LOG_ERROR, "Failed Delaunay triangulation at %i points!",
               points.size());
      continue;
    }
    for (int j = 0; j < delaunay.GetData().edges.size(); ++j) {
      if (delaunay.GetData().edges[j].size() > maxAcceptableTileNeighbors) {
        TraceLog(LOG_ERROR,
                 "Triangulation with %i discarded: %i neighbors at point %i",
                 pointSphereSimulation.pointCount,
                 delaunay.GetData().edges[j].size(), j);
        continue;
      }
    }
    if (saveResults)
      delaunay.ToFile();
  }
}
#pragma endregion

#pragma region FILE IO
bool DelaunayDataGenerationScene::ToFile(const char *path) const {
  Json::Value jsonObject = Json::Value(Json::objectValue);

  jsonObject[VAR_NAME(pointSphereSimulation)] =
      JsonUtility::ToJson(pointSphereSimulation);
  jsonObject[VAR_NAME(camera)] = JsonUtility::ToJson(camera);
  jsonObject[VAR_NAME(cameraController)] =
      JsonUtility::ToJson(cameraController);
  jsonObject[VAR_NAME(maxAcceptableTileNeighbors)] =
      JsonUtility::ToJson(maxAcceptableTileNeighbors);
  jsonObject[VAR_NAME(minPoints)] = JsonUtility::ToJson(minPoints);
  jsonObject[VAR_NAME(maxPoints)] = JsonUtility::ToJson(maxPoints);
  jsonObject[VAR_NAME(step)] = JsonUtility::ToJson(step);
  jsonObject[VAR_NAME(saveResults)] = JsonUtility::ToJson(saveResults);
  jsonObject[VAR_NAME(repeatSimulationForFailedPoints)] =
      JsonUtility::ToJson(repeatSimulationForFailedPoints);
  return JsonUtility::ToFile(path, jsonObject);
}
bool DelaunayDataGenerationScene::FromFile(const char *path) {
  Json::Value jsonObject = JsonUtility::FromFile(path);
  if (jsonObject.isNull())
    return false;
  JsonUtility::FromJson(jsonObject[VAR_NAME(pointSphereSimulation)],
                        &pointSphereSimulation);
  JsonUtility::FromJson(jsonObject[VAR_NAME(camera)], &camera);
  JsonUtility::FromJson(jsonObject[VAR_NAME(cameraController)],
                        &cameraController);
  JsonUtility::FromJson(jsonObject[VAR_NAME(maxAcceptableTileNeighbors)],
                        &maxAcceptableTileNeighbors);
  JsonUtility::FromJson(jsonObject[VAR_NAME(minPoints)], &minPoints);
  JsonUtility::FromJson(jsonObject[VAR_NAME(maxPoints)], &maxPoints);
  JsonUtility::FromJson(jsonObject[VAR_NAME(step)], &step);
  JsonUtility::FromJson(jsonObject[VAR_NAME(saveResults)], &saveResults);
  JsonUtility::FromJson(jsonObject[VAR_NAME(repeatSimulationForFailedPoints)],
                        &repeatSimulationForFailedPoints);
  return true;
}

#pragma endregion

} // namespace TP