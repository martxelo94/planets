#include "point_sphere_simulation.hpp"
#include "engine/core/random.hpp"
#include "engine/core/time.hpp"
#include "engine/core/input/keyboard_device.hpp"
#include "engine/core/debug.hpp"
#include "engine/graphics/color.hpp"
#include "engine/graphics/primitive.hpp"
#include "generator.hpp"
#include <algorithm>


namespace Game
{

  PointSphereSimulation::DistanceComparator::DistanceComparator(
      const std::vector<vec3> &points, int pointIdx)
      : points(points), p(points[pointIdx]) {}

  bool PointSphereSimulation::DistanceComparator::operator()(int a, int b) const
  {
    float dist2A = glm::length2(p - points[a]);
    float dist2B = glm::length2(p - points[b]);
    return dist2A < dist2B;
  }

  void PointSphereSimulation::Initialize()
  {
    radius = generator.ComputeRadiusFromTileCount(pointCount);
    enableUpdate = false;
  }

  void PointSphereSimulation::Update()
  {
    if (!enableUpdate)
      return;
    if (points.empty())
      return;
    if (keyboard.Triggered(GLFW_KEY_SPACE))
      isOptimalSeparation = true;

    RepelPointStep(Engine::time.deltaTime);
    if (isOptimalSeparation || currentIterations >= maxIterations)
      StopSimulation();
    ++currentIterations;
  }

  void PointSphereSimulation::Draw() const
  {
    primitive.DrawSphere(vec3_zero, radius, Color32::grey);
    // primitive.DrawSphereWires(vec3_zero, radius, 24, 24, Color32::black);
    for (int i = 0; i < points.size(); ++i)
    {
      Color c = isOptimalSeparation ? Color32::green : Color32::red;
      primitive.DrawSphere(points[i], generator.tileArea, c);
    }
  }
  void PointSphereSimulation::DrawGui()
  {
    // const float h = 20;
    // Rectangle r = {rect.x, rect.y, rect.width, h};
    // DrawRectangle(r.x, r.y, r.width, h * 4, RED);
    // GuiLabel(r, typeid(PointSphereSimulation).name());
    // r.y += h;
    // GuiLabel(r, TextFormat("Max iterations: %i", maxIterations));
    // r.y += h;
    // float fmaxIterations = maxIterations;
    // GuiSliderBar(r, "min", "max", &fmaxIterations, 0, 10000);
    // maxIterations = (int)fmaxIterations;
    // r.y += h;
    // GuiLabel(r, TextFormat("Current iterations: %i", currentIterations));
    // r.y += h;
    // GuiLabel(r, TextFormat("Repel force: %f", repelForce));
  }
  void PointSphereSimulation::GenerateRandomPointsOverSphere()
  {
    radius = generator.ComputeRadiusFromTileCount(pointCount);
    points.clear();
    points.reserve(pointCount);
    repelForces.clear();
    repelForces.resize(pointCount, vec3_zero);
    for (int i = 0; i < pointCount; ++i)
    {
      vec3 p = glm::normalize(vec3{GetRandomValue(-1.0f, 1.0f),
                                    GetRandomValue(-1.0f, 1.0f),
                                    GetRandomValue(-1.0f, 1.0f)});
      points.push_back(p * radius);
    }
    posAtNearPointSorting.clear();
    posAtNearPointSorting.resize(points.size());
    std::copy(points.cbegin(), points.cend(), posAtNearPointSorting.begin());
    nearPointsToCheck.clear();
    nearPointsToCheck.resize(points.size());
    for (int i = 0; i < nearPointsToCheck.size(); ++i)
      SetNearPoints(i);
  }

  void PointSphereSimulation::StartSimulation()
  {
    GenerateRandomPointsOverSphere();
    currentIterations = 0;
    isOptimalSeparation = false;
    enableUpdate = true;
  }

  void PointSphereSimulation::StopSimulation()
  {
    enableUpdate = false;
    onSimulationStop();
  }

  void PointSphereSimulation::SetNearPoints(int idx)
  {
    std::vector<int> nearPoints;
    nearPoints.reserve(maxNearPointCount + 1);
    for (int i = 0; i < points.size(); ++i)
    {
      if (i == idx)
        continue;
      nearPoints.push_back(i);
      std::sort(nearPoints.begin(), nearPoints.end(),
                DistanceComparator(points, idx));
      if (nearPoints.size() > maxNearPointCount)
        nearPoints.erase(nearPoints.cbegin() + maxNearPointCount,
                         nearPoints.cend());
    }
    nearPointsToCheck[idx] = std::move(nearPoints);
    posAtNearPointSorting[idx] = points[idx];
  }

  void PointSphereSimulation::ComputeForces()
  {
    for (int i = 0; i < points.size(); ++i)
    {
      vec3 force = vec3_zero;
      for (int j = 0; j < nearPointsToCheck[i].size(); ++j)
      {
        vec3 diff = points[i] - points[nearPointsToCheck[i][j]];
        float mag2 = glm::length2(diff);
        force += glm::normalize(diff) / mag2;
      }
      repelForces[i] = force * repelForce;
    }
  }

  void PointSphereSimulation::ApplyRepelForces(float delta)
  {
    int minimalMove = 0;
    for (int i = 0; i < repelForces.size(); ++i)
    {
      vec3 pos = points[i];
      points[i] += repelForces[i] * delta;
      points[i] = glm::normalize(points[i]) * radius;
      vec3 deltaSeparation = points[i] - pos;
      float dist2 = glm::length2(deltaSeparation);
      if (dist2 < minimalDeltaSeparation * minimalDeltaSeparation)
        ++minimalMove;
      deltaSeparation = posAtNearPointSorting[i] - points[i];
      dist2 = glm::length2(deltaSeparation);
      if (dist2 > minimalSeparationForSorting * minimalSeparationForSorting)
        SetNearPoints(i);
    }
    isOptimalSeparation = minimalMove == points.size();
  }

  void PointSphereSimulation::RepelPointStep(float delta)
  {
    ComputeForces();
    ApplyRepelForces(delta);
  }

  std::string PointSphereSimulation::GetDataPath(int pointCount)
  {
    return TextFormat("%splanet_data/%i_tiles/points_%i.json", RESOURCES_PATH, pointCount,
                      pointCount);
  }

  bool PointSphereSimulation::FromFile(int pointCount)
  {
    return FromFile(GetDataPath(pointCount).c_str());
  }

  bool PointSphereSimulation::ToFile() const
  {
    return ToFile(GetDataPath(pointCount).c_str());
  }

  bool PointSphereSimulation::FromFile(const char *path)
  {
    Json::Value jsonObject = JsonUtility::FromFile(path);
    if (jsonObject.isNull())
      return false;
    JsonUtility::FromJson(jsonObject, &points);
    return true;
  }
  bool PointSphereSimulation::ToFile(const char *path) const
  {
    Json::Value jsonObject = JsonUtility::ToJson(points);
    return JsonUtility::ToFile(path, jsonObject);
  }
  Json::Value PointSphereSimulation::ToJson() const
  {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(pointCount)] = JsonUtility::ToJson(pointCount);
    jsonObject[VAR_NAME(maxIterations)] = JsonUtility::ToJson(maxIterations);
    jsonObject[VAR_NAME(minimalDeltaSeparation)] = JsonUtility::ToJson(minimalDeltaSeparation);
    jsonObject[VAR_NAME(minimalSeparationForSorting)] = JsonUtility::ToJson(minimalSeparationForSorting);
    jsonObject[VAR_NAME(maxNearPointCount)] = JsonUtility::ToJson(maxNearPointCount);
    jsonObject[VAR_NAME(repelForce)] = JsonUtility::ToJson(repelForce);
    return jsonObject;
  }
  void PointSphereSimulation::FromJson(const Json::Value &jsonObject)
  {
    JsonUtility::FromJson(jsonObject[VAR_NAME(pointCount)], &pointCount);
    JsonUtility::FromJson(jsonObject[VAR_NAME(maxIterations)], &maxIterations);
    JsonUtility::FromJson(jsonObject[VAR_NAME(minimalDeltaSeparation)], &minimalDeltaSeparation);
    JsonUtility::FromJson(jsonObject[VAR_NAME(minimalSeparationForSorting)], &minimalSeparationForSorting);
    JsonUtility::FromJson(jsonObject[VAR_NAME(maxNearPointCount)], &maxNearPointCount);
    JsonUtility::FromJson(jsonObject[VAR_NAME(repelForce)], &repelForce);
  }
} // namespace TP
