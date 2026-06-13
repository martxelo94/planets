#ifndef POINT_SPHERE_SIMULATION_HPP
#define POINT_SPHERE_SIMULATION_HPP

#include "engine/core/json_utility.hpp"
#include <raylib.h>
#include <string>
#include <vector>
#include <functional>

namespace TP
{
  class PointSphereSimulation
  {
  public:
  int pointCount;
  std::vector<Vector3> points;
  std::function<void(void)> onSimulationStop = nullptr;
  
  float radius;
  // Simulation settings
  bool isOptimalSeparation = false;
  
  bool enableUpdate = false;
  private:
  int maxIterations = 1000;
  int currentIterations = 0;
  // point simulation
   float minimalDeltaSeparation = 0.01f;
    float minimalSeparationForSorting = 0.1f;
    int maxNearPointCount = 10;
    float repelForce = 1.0f;
    std::vector<Vector3> repelForces;
    std::vector<Vector3> posAtNearPointSorting;
    std::vector<std::vector<int>> nearPointsToCheck;

    class DistanceComparator
    {
      const std::vector<Vector3> &points;
      Vector3 p;

    public:
      DistanceComparator(const std::vector<Vector3> &points, int pointIdx);
      bool operator()(int a, int b) const;
    };

  public:
    void Initialize();
    void Update();
    void Draw() const;
    void DrawGui(const Rectangle& rect);

    void StartSimulation();
    void StopSimulation();

  private:
    void GenerateRandomPointsOverSphere();
    void SetNearPoints(int idx);
    void ComputeForces();
    void ApplyRepelForces(float delta);
    void RepelPointStep(float delta);

  public:
    static std::string GetDataPath(int pointCount);

    bool FromFile(int pointCount);
    bool ToFile() const;

    JSON_FILE_IO_DECL(PointSphereSimulation)
    JSON_PARSE_DECL(TP::PointSphereSimulation)

  };
} // namespace TP
#endif