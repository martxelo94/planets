#include "delaunay_test_scene.hpp"
#include "../generator/spherical_delaunay.hpp"
#include "../generator/generator.hpp"
#include "../definitions.h"
#include <functional>
#include <raylib.h>
#define RAYGUI_IMPLEMENTATION
#include "../graphics/raygui.h"

namespace TP
{

  void DelaunayTestScene::Initialize()
  {
    camera.position = {0.0f, 10.0f, 10.0f};
    camera.target = Vector3Zeros;
    camera.up = {0.0f, 1.0f, 0.0f};
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    currentPoints = minPoints;

    pointSphereSimulation.Initialize();

    if (startOnPlay)
      StartToSimulateAll();
  }

  void DelaunayTestScene::Free()
  {
    // TODO: implement me
  }

  void DelaunayTestScene::Update()
  {
    pointSphereSimulation.Update();
  }

  void DelaunayTestScene::Draw()
  {
    BeginMode3D(camera);
    {
      pointSphereSimulation.Draw();
      DrawGrid(10, 1);
    }
    EndMode3D();
  }

  void DelaunayTestScene::DrawGui()
  {
    pointSphereSimulation.DrawGui();
    const int guiWidth = 100;
    const int guiHeight = GetScreenHeight();
    const int guiPosX = GetScreenWidth() - guiWidth;
    const int guiPosY = 0;
    DrawLine(guiPosX, guiPosY, guiPosX, guiHeight, DARKGRAY);
    DrawRectangle(guiPosX, guiPosY, guiWidth, guiHeight, LIGHTGRAY);
    // TODO: GUI inspector
    GuiValueBox(Rectangle{(float)guiPosX, guiPosY, 80, 20}, VAR_NAME(maxAcceptableTileNeighbors), &maxAcceptableTileNeighbors, 3, 16, true);
    GuiValueBox(Rectangle{(float)guiPosX, guiPosY + 30, 80, 20}, VAR_NAME(minPoints), &minPoints, 3, 16, true);
    GuiValueBox(Rectangle{(float)guiPosX, guiPosY + 60, 80, 20}, VAR_NAME(maxPoints), &maxPoints, 3, 16, true);
  }

  void DelaunayTestScene::StartToSimulateAll()
  {
    if (currentPoints > maxPoints)
    {
      TraceLog(LOG_INFO, "Simulation set (%i,%i) FINISHED", minPoints, maxPoints);
      return;
    }
    pointSphereSimulation.pointCount = currentPoints;
    pointSphereSimulation.onSimulationStop =
        std::bind(&DelaunayTestScene::OnSimulateAllStop, this);
    pointSphereSimulation.StartSimulation();
  }
  void DelaunayTestScene::OnSimulateAllStop()
  {
    pointSphereSimulation.onSimulationStop = nullptr;
    bool success = GeneratePlanetPointData();
    TraceLog(LOG_INFO, "Sphere triangulation with %i points finished. %s",
             pointSphereSimulation.pointCount, success ? "SUCCESS" : "FAILED");
    if (success || !repeatSimulationForFailedPoints)
      currentPoints += step;
    StartToSimulateAll();
  }

  void DelaunayTestScene::StartToSimulateCurrent()
  {
    pointSphereSimulation.pointCount = currentPoints;
    pointSphereSimulation.onSimulationStop =
        std::bind(&DelaunayTestScene::OnSimulateCurrentStop, this);
    pointSphereSimulation.StartSimulation();
  }

  void DelaunayTestScene::OnSimulateCurrentStop()
  {
    pointSphereSimulation.onSimulationStop = nullptr;
    bool success = GeneratePlanetPointData();
    TraceLog(LOG_INFO, "Sphere triangulation with %i points finished. %s",
             pointSphereSimulation.pointCount, success ? "SUCCESS" : "FAILED");
    if (!success && repeatSimulationForFailedPoints)
      StartToSimulateCurrent();
  }

  bool DelaunayTestScene::GeneratePlanetPointData()
  {
    if (saveResults)
      pointSphereSimulation.ToFile();
    SphericalDelaunay delaunay = SphericalDelaunay(pointSphereSimulation.points);

    if (!delaunay.Incremental())
    {
      TraceLog(LOG_ERROR, "Failed Delaunay triangulation at %i points!",
               pointSphereSimulation.pointCount);
      return false;
    }
    for (int i = 0; i < delaunay.GetData().edges.size(); ++i)
    {
      if (delaunay.GetData().edges[i].size() > maxAcceptableTileNeighbors)
      {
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

  void DelaunayTestScene::RemakeAllTriangulations()
  {
    for (int i = minPoints; i <= maxPoints; i += step)
    {
      bool success = pointSphereSimulation.FromFile(i);
      if (success)
        continue;
      const std::vector<Vector3> &points = pointSphereSimulation.points;
      SphericalDelaunay delaunay = SphericalDelaunay(points);
      if (delaunay.Incremental())
      {
        TraceLog(LOG_ERROR, "Failed Delaunay triangulation at %i points!",
                 points.size());
        continue;
      }
      for (int j = 0; j < delaunay.GetData().edges.size(); ++j)
      {
        if (delaunay.GetData().edges[j].size() > maxAcceptableTileNeighbors)
        {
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