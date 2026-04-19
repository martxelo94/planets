#include "delaunay_test_scene.hpp"
#include "../generator/spherical_delaunay.hpp"
#include "../generator/generator.hpp"
#include <functional>
#include <raylib.h>
namespace TP {

void DelaunayTestScene::Initialize() {
  currentPoints = minPoints;
  if (startOnPlay)
    StartToSimulateAll();
}

void DelaunayTestScene::Free() {
  // TODO: implement me
}

void DelaunayTestScene::Update() {
  // TODO: implement me
}

void DelaunayTestScene::Draw() {
  BeginDrawing();
  BeginMode3D(camera);
  {
    DrawSphere(Vector3Zeros, pointSphereSimulation.radius, DARKGRAY);
    for(int i = 0; i < pointSphereSimulation.pointCount; ++i){
      Color c = pointSphereSimulation.isOptimalSeparation? GREEN : RED;
      DrawSphere(pointSphereSimulation.points[i], generator.tileArea, c);
    }
  }
  EndMode3D();
  EndDrawing();
}

void DelaunayTestScene::DrawGui() {
  // TODO: implement me
}

void foo() {}
void DelaunayTestScene::StartToSimulateAll() {
  if (currentPoints > maxPoints) {
    TraceLog(LOG_INFO, "Simulation set (%i,%i) FINISHED", minPoints, maxPoints);
    return;
  }
  pointSphereSimulation.pointCount = currentPoints;
  pointSphereSimulation.onSimulationStop =
      std::bind(&DelaunayTestScene::OnSimulateAllStop, this);
  pointSphereSimulation.StartSimulation();
}
void DelaunayTestScene::OnSimulateAllStop() {
  pointSphereSimulation.onSimulationStop = nullptr;
  bool success = GeneratePlanetPointData();
  TraceLog(LOG_INFO, "Sphere triangulation with %i points finished. %s",
           pointSphereSimulation.pointCount, success ? "SUCCESS" : "FAILED");
  if (success || !repeatSimulationForFailedPoints)
    currentPoints += step;
  StartToSimulateAll();
}

void DelaunayTestScene::StartToSimulateCurrent() {
  pointSphereSimulation.pointCount = currentPoints;
  pointSphereSimulation.onSimulationStop =
      std::bind(&DelaunayTestScene::OnSimulateCurrentStop, this);
  pointSphereSimulation.StartSimulation();
}

void DelaunayTestScene::OnSimulateCurrentStop() {
  pointSphereSimulation.onSimulationStop = nullptr;
  bool success = GeneratePlanetPointData();
  TraceLog(LOG_INFO, "Sphere triangulation with %i points finished. %s",
           pointSphereSimulation.pointCount, success ? "SUCCESS" : "FAILED");
  if (!success && repeatSimulationForFailedPoints)
    StartToSimulateCurrent();
}

bool DelaunayTestScene::GeneratePlanetPointData() {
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

void DelaunayTestScene::RemakeAllTriangulations() {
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
} // namespace TP