#include "spherical_delaunay.hpp"
#include "engine/core/geometry.h"
#include "delaunay.hpp"
#include <algorithm>
#include <numeric>
#include <raylib.h>
#include <raymath.h>

#pragma region CONSTRUCTOR
SphericalDelaunay::SphericalDelaunay(const std::vector<Vector3> &points3D)
    : points3D(points3D),
      Delaunay(StereographicsProjectionFromLastPoint(points3D)) {}
#pragma endregion
#pragma region TRIANGULATION
bool SphericalDelaunay::Incremental()
{
  if (!Delaunay::Incremental())
    return false;
  TriangulateLastPoint();
  OrderAllEdges();
  return true;
}
bool SphericalDelaunay::AddEdge(IndexType pointA, IndexType pointB) {
  if (HasEdge(pointA, pointB))
    return false;
  { // Insert Point B into A

    VectorIndexType &adjacentPoints = data.edges[pointA];
    if (adjacentPoints.empty())
      adjacentPoints.push_back(pointB);
    else {
      assert(std::find(adjacentPoints.cbegin(), adjacentPoints.cend(),
                       pointB) == adjacentPoints.cend());
      adjacentPoints.push_back(pointB);
      OrderEdges(pointA);
    }
  }
  { // Insert Point A into B

    VectorIndexType &adjacentPoints = data.edges[pointB];
    if (adjacentPoints.empty())
      adjacentPoints.push_back(pointA);
    else {
      assert(std::find(adjacentPoints.cbegin(), adjacentPoints.cend(),
                       pointA) == adjacentPoints.cend());
      adjacentPoints.push_back(pointA);
      OrderEdges(pointB);
    }
  }
  return true;
}
void SphericalDelaunay::ConnectTriangle(IndexType triangleCount,
                                        IndexType lastPointIdx,
                                        IndexType triIdx, IndexType currentIdx,
                                        AdjacencyMap &edgeAdjacency)
{
  IndexType idx1 = (currentIdx + 1) % 3;
  IndexType idx2 = (currentIdx + 2) % 3;
  LongIndexType key =
      MakeLongIndexType(lastPointIdx, data.triangles[triIdx + idx1]);
  auto it = edgeAdjacency.find(key);
  if (it != edgeAdjacency.cend())
  {
#if !NDEBUG
    TraceLog(LOG_WARNING, "Key1 already exists. Key {%i,%i}", lastPointIdx,
             data.triangles[triIdx + idx1]);
#endif
  }
  else
  {
    edgeAdjacency[key] = triangleCount;
  }
  key = MakeLongIndexType(data.triangles[triIdx + idx2], lastPointIdx);
  it = edgeAdjacency.find(key);
  if (it != edgeAdjacency.cend())
  {
#if !NDEBUG
    TraceLog(LOG_WARNING, "Key2 already exists. Key {%i,%i}",
             data.triangles[triIdx + idx2], lastPointIdx);
#endif
  }
  else
  {
    edgeAdjacency[key] = triangleCount;
  }
  data.triangleAdjacency[triIdx + currentIdx] = triangleCount;

  data.triangles[triangleCount + currentIdx] = lastPointIdx;
  data.triangles[triangleCount + idx1] = data.triangles[triIdx + idx1];
  data.triangles[triangleCount + idx2] = data.triangles[triIdx + idx2];

  data.triangleAdjacency[triangleCount + currentIdx] = triIdx;

  AddEdge(lastPointIdx, data.triangles[triIdx + idx1]);
  AddEdge(lastPointIdx, data.triangles[triIdx + idx2]);
}

void SphericalDelaunay::TriangulateLastPoint()
{
  IndexType lastPointIdx = (IndexType)points3D.size() - 1;
  VectorIndexType openTriangles;
  openTriangles.reserve(9); // asume the maximum edges at polygon hull
  for (int i = 0; i < data.triangleAdjacency.size(); i += 3)
  {
    if (data.triangleAdjacency[i + 0] != -1 &&
        data.triangleAdjacency[i + 1] != -1 &&
        data.triangleAdjacency[i + 2] != -1)
      continue;
    openTriangles.push_back(i);
  }
  IndexType lastTriIdx = (IndexType)data.triangles.size();
  IndexType triangleCount = lastTriIdx;
  // expand array
  data.triangles.resize(data.triangles.size() + openTriangles.size() * 3, -1);
  data.triangleAdjacency.resize(data.triangles.size(), -1);
  data.edges.push_back({});

  AdjacencyMap edgeTriangles;
  for (int i = 0; i < openTriangles.size(); ++i)
  {
    int triIdx = openTriangles[i];
    for (int j = 0; j < 3; ++j)
    {
      if (data.triangleAdjacency[triIdx + j] != -1)
        continue;
      ConnectTriangle(triangleCount, lastPointIdx, triIdx, j, edgeTriangles);
    }
    triangleCount += 3;
  }
  for (int i = lastTriIdx; i < triangleCount; i += 3)
  {
    for (int j = 0; j < 3; ++j)
    {
      if (data.triangleAdjacency[i + j] != -1)
        continue;
      data.triangleAdjacency[i + j] =
          edgeTriangles[MakeLongIndexType(lastPointIdx, data.triangles[i + j])];
    }
  }
#if !NDEBUG
  if (data.edges.back().size() != openTriangles.size())
  {
    TraceLog(LOG_ERROR,
             "Last point edges: %i does not match with open triangles %i",
             data.edges.back().size(), openTriangles.size());
  }
  for (int i = 0; i < data.triangleAdjacency.size(); ++i)
  {
    if (data.triangleAdjacency[i] == -1)
    {
      TraceLog(LOG_ERROR, "Triangle %i missing adjacency!", i);
    }
  }
#endif
}
#pragma endregion
#pragma region UTILITY
std::vector<Vector2> SphericalDelaunay::StereographicsProjectionFromLastPoint(
    const std::vector<Vector3> &points3D) const
{
  std::vector<Vector2> points2D;
  points2D.resize(points3D.size() - 1);
  const Vector3 polePoint = Vector3Normalize(points3D.back());
  Vector3 up = Vector3UnitY;
  Vector3 poleXdown = Vector3CrossProduct(polePoint, up);
  if (FloatEquals(Vector3LengthSqr(poleXdown), 0.0f))
  {
    up = Vector3UnitZ;
    poleXdown = Vector3CrossProduct(polePoint, up);
  }
  assert(!FloatEquals(Vector3LengthSqr(poleXdown), 0.0f));
  Quaternion rotProjection;
  rotProjection.x = poleXdown.x;
  rotProjection.y = poleXdown.y;
  rotProjection.z = poleXdown.z;
  rotProjection.w = 1.0f + Vector3DotProduct(polePoint, up);
  rotProjection = QuaternionNormalize(rotProjection);

  float radius = Vector3Length(points3D.back());
  for (int i = 0; i < points2D.size(); ++i)
  {
    Vector3 p = Vector3RotateByQuaternion(points3D[i], rotProjection);
    points2D[i] = {p.x / (radius - p.y), p.z / (radius - p.y)};
  }
  return points2D;
}

void SphericalDelaunay::OrderAllEdges()
{
  for (int i = 0; i < points3D.size(); ++i)
    OrderEdges(i);
}

void SphericalDelaunay::OrderEdges(IndexType pointIdx)
{
  Vector3 origin = points3D[pointIdx];
  Vector3 normal = Vector3Normalize(origin);
  std::vector<Vector3> projectedPoints =
      ProjectPointsInPlaneFromPointIdx(pointIdx, origin, normal);
  VectorIndexType adjacentOrder = VectorIndexType(projectedPoints.size(), 0);
  std::iota(adjacentOrder.begin(), adjacentOrder.end(), 0);
  assert((projectedPoints.size() > 0) &&
         TextFormat("projectedPoints=%i;points3D=%i", projectedPoints.size(),
                    points3D.size()));
  std::sort(
      adjacentOrder.begin(), adjacentOrder.end(),
      AngleComparator(points3D, origin, projectedPoints[0] - origin, normal));
  VectorIndexType copyEdges = data.edges[pointIdx];
  for (int i = 0; i < copyEdges.size(); ++i)
    data.edges[pointIdx][i] = copyEdges[adjacentOrder[i]];
}

std::vector<Vector3> SphericalDelaunay::ProjectPointsInPlaneFromPointIdx(
    IndexType pointIdx, Vector3 origin, Vector3 normal) const
{
  std::vector<Vector3> projectedPoints;
  projectedPoints.resize(data.edges[pointIdx].size());
  for (int i = 0; i < projectedPoints.size(); ++i)
  {
    Vector3 p = points3D[data.edges[pointIdx][i]];
    projectedPoints[i] = ProjectPointToPlane(p, origin, normal);
  }
  return projectedPoints;
}

SphericalDelaunay::AngleComparator::AngleComparator(
    const std::vector<Vector3> &points, Vector3 p, Vector3 lp, Vector3 axis)
    : points(points), p(p), lp(lp), axis(axis) {}

bool SphericalDelaunay::AngleComparator::operator()(IndexType a,
                                                    IndexType b) const
{
  float angleA = Vector3Angle(points[a] - p, lp);
  float angleB = Vector3Angle(points[b] - p, lp);
  return angleA < angleB;
}
#pragma endregion