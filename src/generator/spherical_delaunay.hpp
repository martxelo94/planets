#ifndef SPHERICAL_DELAUNAY_HPP
#define SPHERICAL_DELAUNAY_HPP

#include "delaunay.hpp"
#include <raymath.h>

class SphericalDelaunay : public Delaunay {
#pragma region DATA
  std::vector<Vector3> points3D;
#pragma endregion
#pragma region CONSTRUCTOR
public:
  SphericalDelaunay(const std::vector<Vector3> &points3D);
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
  std::vector<Vector2> StereographicsProjectionFromLastPoint(
      const std::vector<Vector3> &points3D) const;
  void OrderAllEdges();
  void OrderEdges(IndexType pointIdx);
  std::vector<Vector3> ProjectPointsInPlaneFromPointIdx(IndexType pointIdx,
                                                        Vector3 origin,
                                                        Vector3 normal) const;

  struct AngleComparator {
    const std::vector<Vector3> &points;
    Vector3 p, lp, axis;
    AngleComparator(const std::vector<Vector3> &points, Vector3 p, Vector3 lp,
                    Vector3 axis);
    bool operator()(IndexType a, IndexType b) const;
  };

#pragma endregion
};

#endif