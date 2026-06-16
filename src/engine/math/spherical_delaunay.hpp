#ifndef SPHERICAL_DELAUNAY_HPP
#define SPHERICAL_DELAUNAY_HPP

#include "delaunay.hpp"

namespace Engine::Math {

class SphericalDelaunay : public Delaunay {
#pragma region DATA
  std::vector<vec3> points3D;
#pragma endregion
#pragma region CONSTRUCTOR
public:
  SphericalDelaunay(const std::vector<vec3> &points3D);
#pragma endregion
#pragma region TRIANGULATION
public:
  bool Incremental();

private:
  bool AddEdge(IndexType pointA, IndexType pointB);
  void ConnectTriangle(IndexType triangleCount, IndexType lastPointIdx,
                       IndexType triIdx, IndexType currentIdx,
                       AdjacencyMap &edgeAdjacency);
  void TriangulateLastPoint();
#pragma endregion

#pragma region UTILITY
private:
  std::vector<vec2> StereographicsProjectionFromLastPoint(
      const std::vector<vec3> &points3D) const;
  void OrderAllEdges();
  void OrderEdges(IndexType pointIdx);
  std::vector<vec3> ProjectPointsInPlaneFromPointIdx(IndexType pointIdx,
                                                     vec3 origin,
                                                     vec3 normal) const;

  struct AngleComparator {
    const std::vector<vec3> &points;
    vec3 p, lp, axis;
    AngleComparator(const std::vector<vec3> &points, vec3 p, vec3 lp,
                    vec3 axis);
    bool operator()(IndexType a, IndexType b) const;
  };

#pragma endregion
};

} // namespace Engine::Math

#endif