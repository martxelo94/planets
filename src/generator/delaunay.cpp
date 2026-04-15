#include "delaunay.hpp"
#include "../utility/geometry.h"
#include <algorithm>
#include <bits/types/error_t.h>
#include <cassert>
#include <climits>
#include <iostream>
#include <json-c/json.h>
#include <json-c/json_object.h>
#include <json-c/json_types.h>
#include <limits>
#include <numeric>
#include <raylib.h>
#include <raymath.h>

#pragma region CONSTRUCTOR

Delaunay::ComparableTriangle::ComparableTriangle(IndexType index, IndexType a,
                                                 IndexType b, IndexType c)
    : triangleIndex(index), orderedIndexTriangle({a, b, c}) {
  std::sort(orderedIndexTriangle.begin(), orderedIndexTriangle.end());
}
bool Delaunay::ComparableTriangle::operator<(
    const ComparableTriangle &other) const {
  if (orderedIndexTriangle[0] != other.orderedIndexTriangle[0])
    return orderedIndexTriangle[0] < other.orderedIndexTriangle[0];
  else if (orderedIndexTriangle[1] != other.orderedIndexTriangle[1])
    return orderedIndexTriangle[1] < other.orderedIndexTriangle[1];
  return orderedIndexTriangle[2] < other.orderedIndexTriangle[2];
}

Delaunay::DistanceComparator::DistanceComparator(
    const std::vector<Vector2> &points, IndexType refPointIdx)
    : points(points), p(points[refPointIdx]) {}
bool Delaunay::DistanceComparator::operator()(IndexType a, IndexType b) const {
  float dist2a = Vector2DistanceSqr(p, points[a]);
  float dist2b = Vector2DistanceSqr(p, points[b]);
  return dist2a < dist2b;
}

Delaunay::AngleComparator::AngleComparator(const std::vector<Vector2> &points,
                                           Vector2 p, Vector2 lp,
                                           bool clockwise)
    : points(points), p(p), lp(lp), dir(clockwise ? 1 : -1) {}
bool Delaunay::AngleComparator::operator()(IndexType a, IndexType b) const {
  float angleA = Vector2Angle(points[a] - p, lp);
  float angleB = Vector2Angle(points[b] - p, lp);
  return angleA < angleB;
}
Delaunay::Delaunay(const std::vector<Vector2> &points) {
  this->points = std::vector<Vector2>(points.size() + 4);
  std::copy(points.cbegin(), points.cend(), this->points.begin());
}

#pragma endregion

#pragma region INCREMENTAL DELAUNAY

bool Delaunay::Incremental() {
  if (!SanityChecks())
    return false;
  AddContentionPoints();
  data.edges = AdjacencyArray(points.size(), VectorIndexType());

  AddEdge(0, 1);
  AddEdge(1, 2);
  AddEdge(2, 3);
  AddEdge(3, 0);
  AddEdge(0, 2);

  for (int i = 4; i < points.size(); ++i) {
    bool insertionSuccess = InsertPoint(i);
    if (!insertionSuccess)
      return false;
  }
  RemoveContentionPoints();

  return Triangulate();
}

void Delaunay::AddEdge(IndexType pointA, IndexType pointB) {
  VectorIndexType &adjacentPointsA = data.edges[pointA];
  if (std::find(adjacentPointsA.cbegin(), adjacentPointsA.cend(), pointB) !=
      adjacentPointsA.cend())
    adjacentPointsA.push_back(pointB);
  VectorIndexType &adjacentPointsB = data.edges[pointB];
  if (std::find(adjacentPointsB.cbegin(), adjacentPointsB.cend(), pointA) !=
      adjacentPointsB.cend())
    adjacentPointsB.push_back(pointA);
}

bool Delaunay::InsertPoint(IndexType pointIdx) {
  VectorIndexType closestPoints = SortByDistance(pointIdx);
  for (int i = 0; i < closestPoints.size(); ++i) {
    IndexType closestIdx = closestPoints[i];
    Triangle enclosingTriangle = GetEnclosingTriangle(pointIdx, closestIdx);
    if (enclosingTriangle[0] < 0)
      continue;

    AddEdge(pointIdx, enclosingTriangle[0]);
    AddEdge(pointIdx, enclosingTriangle[1]);
    AddEdge(pointIdx, enclosingTriangle[2]);

    InspectEdge(pointIdx, enclosingTriangle[0], enclosingTriangle[1]);
    InspectEdge(pointIdx, enclosingTriangle[1], enclosingTriangle[2]);
    InspectEdge(pointIdx, enclosingTriangle[2], enclosingTriangle[0]);
    return true;
  }
#ifndef NDEBUG
  std::cout << "Failed to insert point " << pointIdx << std::endl;
#endif
  return false;
}

void Delaunay::InspectEdge(IndexType pointIdx, IndexType pointA,
                           IndexType pointB) {
  VectorIndexType quadPoints;
  for (int i = 0; i < data.edges[pointA].size(); ++i) {
    if (data.edges[pointA][i] == pointIdx)
      continue;
    if (std::find(data.edges[pointB].cbegin(), data.edges[pointB].cend(),
                  data.edges[pointA][i]) == data.edges[pointB].cend())
      continue;
    quadPoints.push_back((data.edges[pointA][i]));
  }
  if (quadPoints.empty())
    return;

  std::sort(quadPoints.begin(), quadPoints.end(),
            DistanceComparator(points, pointIdx));
  Circle circle =
      GetCircumcircle(points[pointIdx], points[pointA], points[pointB]);

#ifndef NDEBUG
  if (circle.radius2 == -1)
    std::cout << TextFormat("Failed to create circumcircle with point idexes "
                            "{%i,%i,%i}. These points form a line.",
                            pointIdx, pointA, pointB)
              << std::endl;
#endif
  if (circle.radius2 == -1)
    return;

  IndexType conflictingPoint = -1;
  for (int i = 0; i < quadPoints.size(); ++i) {
    if (IsPointInsideCircle(points[quadPoints[i]], circle))
      continue;
    conflictingPoint = quadPoints[i];
    break;
  }
  if (conflictingPoint == -1)
    return;

  data.edges[pointA].erase(
      std::find(data.edges[pointA].begin(), data.edges[pointA].end(), pointB));
  data.edges[pointB].erase(
      std::find(data.edges[pointB].begin(), data.edges[pointB].end(), pointA));

  AddEdge(pointIdx, conflictingPoint);

  InspectEdge(pointIdx, pointA, conflictingPoint);
  InspectEdge(pointIdx, conflictingPoint, pointB);
}

std::vector<Delaunay::IndexType> Delaunay::SortByDistance(IndexType pointIdx) {
  VectorIndexType range = VectorIndexType(pointIdx, 0);
  std::iota(range.begin(), range.end(), 0);
  std::sort(range.begin(), range.end(), DistanceComparator(points, pointIdx));
  return range;
}
Delaunay::Triangle Delaunay::GetEnclosingTriangle(IndexType pointIdx,
                                                  IndexType closestIdx) {
  VectorIndexType &closestEdges = data.edges[closestIdx];
  std::sort(closestEdges.begin(), closestEdges.end(),
            DistanceComparator(points, pointIdx));
  Vector2 p = points[pointIdx];
  Vector2 a = points[closestIdx];
  for (int i = 0; i < closestEdges.size() - 1; ++i) {
    Vector2 b = points[closestEdges[i]];
    VectorIndexType &closestEdges2 = data.edges[closestEdges[i]];
    std::sort(closestEdges2.begin(), closestEdges2.end(),
              DistanceComparator(points, pointIdx));
    for (int j = i + 1; j < closestEdges.size(); ++j) {
      if (std::find(closestEdges2.cbegin(), closestEdges2.cend(),
                    closestEdges[j]) == closestEdges2.cend())
        continue;
      Vector2 c = points[closestEdges[j]];
      bool insideTriangle = IsPointInsideTriangle(p, a, b, c);
      if (!insideTriangle)
        continue;
      return (Triangle){{closestIdx, closestEdges[i], closestEdges[j]}};
    }
  }
  return (Triangle){{-1, -1, -1}};
}

void Delaunay::AddContentionPoints() {
  points.reserve(points.size() + 4);
  Vector2 minBound = {std::numeric_limits<float>::max(),
                      std::numeric_limits<float>::max()};
  Vector2 maxBound = {std::numeric_limits<float>::lowest(),
                      std::numeric_limits<float>::lowest()};
  for (int i = 0; i < points.size(); ++i) {
    Vector2 p = points[i];
    if (minBound.x > p.x)
      minBound.x = p.x;
    if (minBound.y > p.y)
      minBound.y = p.y;
    if (maxBound.x < p.x)
      maxBound.x = p.x;
    if (maxBound.y < p.y)
      maxBound.y = p.y;
  }
  points.push_back(minBound - Vector2One());
  points.push_back({minBound.x - 1, maxBound.y + 1});
  points.push_back(maxBound + Vector2One());
  points.push_back({maxBound.x + 1, minBound.y - 1});
}
void Delaunay::RemoveContentionPoints() {
  VectorIndexType potentialHull;
  for (int i = points.size() - 4; i < points.size(); ++i) {
    for (int j = 0; j < data.edges[i].size(); ++j) {
      IndexType idx = data.edges[i][j];
      if (idx >= points.size() - 4)
        continue;
      if (std::find(potentialHull.cbegin(), potentialHull.cend(), idx) ==
          potentialHull.cend())
        potentialHull.push_back(idx);
      VectorIndexType &edges = data.edges[idx];
      edges.erase(std::find(edges.cbegin(), edges.cend(), i));
    }
  }
  // Brute force disconected points
  for (int i = 0; i < potentialHull.size() - 2; ++i) {
    IndexType idx_i = potentialHull[i];
    Vector2 a = points[idx_i];
    for (int j = i + 1; j < potentialHull.size() - 1; ++j) {
      IndexType idx_j = potentialHull[j];
      Vector2 b = points[idx_j];
      for (int k = j + 1; k < potentialHull.size(); ++k) {
        IndexType idx_k = potentialHull[k];
        Vector2 c = points[idx_k];
        // circumcircle check
        Circle circle = GetCircumcircle(a, b, c);
        bool valid = false;
        for (int l = 0; l < points.size() - 4; ++l) {
          if (l == idx_i)
            continue;
          if (l == idx_j)
            continue;
          if (l == idx_k)
            continue;
          valid = !IsPointInsideCircle(points[l], circle);
          if (!valid)
            break;
        }
        if (valid) {
          AddEdge(idx_i, idx_j);
          AddEdge(idx_j, idx_k);
          AddEdge(idx_k, idx_i);
        }
      }
    }
  }
  for (int i = 0; i < 4; ++i) {
    points.pop_back();
    data.edges.pop_back();
  }
}

#pragma endregion

#pragma region TRIANGULATE

bool Delaunay::Triangulate() {
  for (int i = 0; i < data.edges.size(); ++i)
    SortEdgesByAngle(i);
  AdjacencyMap edgeAdjacency = GetEdgeAdjacency(data.edges);
  if (edgeAdjacency.empty())
    return false;
  data.triangles =
      MakeTrianglesFromEdgeAdjacency(data.edges.size(), edgeAdjacency);
  data.triangleAdjacency = MakeTriangleAdjacencyFromTriangles(data.triangles);
  return true;
}
Delaunay::AdjacencyArray
Delaunay::MakeEdgesFromTriangles(const VectorIndexType &triangles) {
  AdjacencyMap edgeAdjacency = GetEdgeAdjacency(triangles);
  IndexType vertexCount = edgeAdjacency.size() / 2 - triangles.size() / 3 + 2;
  AdjacencyArray edges = AdjacencyArray(vertexCount, VectorIndexType());
  for (int i = 0; i < triangles.size(); i += 3) {
    IndexType i0 = triangles[i];
    IndexType i1 = triangles[i + 1];
    IndexType i2 = triangles[i + 2];

    assert((std::find(edges[i0].cbegin(), edges[i0].cend(), i1) ==
            edges[i0].cend()) &&
           TextFormat("Edge %i already contains %i", i0, i1));
    edges[i0].push_back(i1);

    assert((std::find(edges[i1].cbegin(), edges[i1].cend(), i2) ==
            edges[i1].cend()) &&
           TextFormat("Edge %i already contains %i", i1, i2));
    edges[i1].push_back(i2);

    assert((std::find(edges[i2].cbegin(), edges[i2].cend(), i0) ==
            edges[i2].cend()) &&
           TextFormat("Edge %i already contains %i", i2, i0));
    edges[i2].push_back(i0);
  }
  return edges;
}
Delaunay::VectorIndexType
Delaunay::MakeTrianglesFromEdgeAdjacency(IndexType vertexCount,
                                         AdjacencyMap &edgeAdjacency) {
  VectorIndexType triangles;
  triangles.reserve((2 + edgeAdjacency.size() / 2 - vertexCount) * 2);
  while (edgeAdjacency.size() > 0) {
    const std::pair<AdjacencyMapKeyType, IndexType> &kvp =
        *edgeAdjacency.begin();
    AdjacencyMapKeyType key = kvp.first;
    IndexType i0 = -1, i1 = -1, i2 = -1;

    assert((edgeAdjacency.find(key) != edgeAdjacency.cend()) &&
           TextFormat("Edge %i,%i does not complete a triangle", i0, i1));

    SplitLong(key, &i0, &i1);
    i2 = kvp.second;

    triangles.push_back(i0);
    triangles.push_back(i1);
    triangles.push_back(i2);

    edgeAdjacency.erase(key);
    key = AdjacencyKey(i1, i2);
    edgeAdjacency.erase(key);
    key = AdjacencyKey(i2, i0);
    edgeAdjacency.erase(key);
  }
  return triangles;
}
Delaunay::VectorIndexType
Delaunay::MakeTriangleAdjacencyFromTriangles(const VectorIndexType &triangles) {
  AdjacencyMap triangleAdjacency;
  for (int i = 0; i < triangles.size(); i += 3) {
    IndexType i0 = triangles[i];
    IndexType i1 = triangles[i + 1];
    IndexType i2 = triangles[i + 2];

    triangleAdjacency.insert({AdjacencyKey(i0, i1), i + 2});
    triangleAdjacency.insert({AdjacencyKey(i1, i2), i});
    triangleAdjacency.insert({AdjacencyKey(i2, i0), i + 1});
  }
  VectorIndexType adjacencyTriangles;
  adjacencyTriangles.reserve(triangles.size());
  for (int i = 0; i < triangles.size(); i += 3) {
    IndexType i0 = triangles[i];
    IndexType i1 = triangles[i + 1];
    IndexType i2 = triangles[i + 2];

    IndexType a0 = -1, a1 = -1, a2 = -1;
    AdjacencyMapKeyType key = AdjacencyKey(i1, i0);
    a2 = triangleAdjacency.at(key);
    key = AdjacencyKey(i2, i1);
    a0 = triangleAdjacency.at(key);
    key = AdjacencyKey(i0, i2);
    a1 = triangleAdjacency.at(key);

    adjacencyTriangles[i] = a0;
    adjacencyTriangles[i + 1] = a1;
    adjacencyTriangles[i + 2] = a2;
  }
  return adjacencyTriangles;
}
void AddPointIdxToAdjacencyMap(Delaunay::IndexType i, Delaunay::IndexType i0,
                               Delaunay::IndexType i1,
                               Delaunay::AdjacencyMap &edgeAdjacency) {
  Delaunay::AdjacencyMapKeyType key = Delaunay::AdjacencyKey(i0, i1);
  if (edgeAdjacency.find(key) != edgeAdjacency.cend()) {
    Delaunay::IndexType containIdx = edgeAdjacency.at(key);
    std::cout << TextFormat(
        "Key (%i,%i) already exists with point %i. Can't add for point %i", i0,
        i1, containIdx, i);
  }
  edgeAdjacency[key] = i;
}
Delaunay::AdjacencyMap Delaunay::GetEdgeAdjacency(const AdjacencyArray &edges) {
  AdjacencyMap edgeAdjacency;
  for (int i = 0; i < edges.size(); ++i) {
    assert((edges[i].size() >= 2) &&
           TextFormat("Point %i should hace 2 edges at least!"));
    ::AddPointIdxToAdjacencyMap(i, edges[i].front(), edges[i].back(),
                                edgeAdjacency);
    for (int j = 0; j < edges[i].size() - 1; ++j) {
      ::AddPointIdxToAdjacencyMap(i, edges[i][j], edges[i][j + 1],
                                  edgeAdjacency);
    }
  }
  return edgeAdjacency;
}
Delaunay::AdjacencyMap
Delaunay::GetEdgeAdjacency(const VectorIndexType &triangles) {
  assert((triangles.size() % 3) == 0);
  AdjacencyMap edgeAdjacency;
  for (int i = 0; i < triangles.size(); i += 3) {
    IndexType i0 = triangles[i];
    IndexType i1 = triangles[i + 1];
    IndexType i2 = triangles[i + 2];
    AdjacencyMapKeyType key = AdjacencyKey(i0, i1);
    edgeAdjacency[key] = i2;
    key = AdjacencyKey(i1, i2);
    edgeAdjacency[key] = i0;
    key = AdjacencyKey(i2, i0);
    edgeAdjacency[key] = i1;
  }
  return edgeAdjacency;
}

#pragma endregion

#pragma region UTILITY
void Delaunay::SortEdgesByAngle(IndexType pointIdx) {
  Vector2 p = points[pointIdx];
  Vector2 lp = points[data.edges[pointIdx][0]] - p;
  std::sort(data.edges[pointIdx].begin(), data.edges[pointIdx].end(),
            AngleComparator(points, p, lp));
}
bool Delaunay::SanityChecks() {
  if (points.size() < 3) {
    TraceLog(LOG_ERROR, "Less than 3 points to triangulate");
    return false;
  }
  for (int i = 0; i < points.size() - 1; ++i) {
    for (int j = i + 1; j < points.size(); ++j) {
      float distSqr = Vector2DistanceSqr(points[i], points[j]);
      if (!FloatEquals(distSqr, 0.0f))
        continue;
      TraceLog(LOG_ERROR,
               "Points %i and %i are too close. Triangulation may fail...", i,
               j);
      return false;
    }
  }
  return true;
}
bool Delaunay::IsConvexHullEdge(IndexType a, IndexType b, IndexType exclude,
                                const VectorIndexType &subset) const {
  LineSegment ls = {points[a], points[b]};
  for (int i = 0; i < subset.size(); ++i) {
    if (subset[i] == exclude)
      continue;
    Vector2 p = points[subset[i]];
    if (!IsAtLeftSide(p, ls))
      return false;
  }
  return true;
}
Delaunay::AdjacencyMapKeyType Delaunay::AdjacencyKey(IndexType a, IndexType b) {
  AdjacencyMapKeyType key =
      (((AdjacencyMapKeyType)a) << (sizeof(IndexType) * CHAR_BIT)) |
      ((AdjacencyMapKeyType)b);
  return key;
}
void Delaunay::SplitLong(AdjacencyMapKeyType l, IndexType *a, IndexType *b) {
  *a = (IndexType)(l >> (sizeof(IndexType) * CHAR_BIT));
  *b = (IndexType)l;
}
const Delaunay::Data &Delaunay::GetData() const { return data; }

#pragma endregion

#pragma region SAVE/LOAD
std::string Delaunay::GetDataPath(IndexType pointCount) {
  return TextFormat("resources/planet_data/%i_tiles/triangulation_%i",
                    pointCount, pointCount);
}
bool Delaunay::Load(const char *path, Data *data) {
  char *fileData = LoadFileText(path);
  TraceLog(LOG_INFO, "Load Delaunay:%s\nPATH:%s",
           fileData != NULL ? "SUCCESS" : "FAIL", path);
  if (fileData == NULL)
    return false;
  json_object *jsonObject = json_tokener_parse(fileData);
  // DATA OBJECT
  json_object *jsonData = json_object_object_get(jsonObject, "data");
  // EDGES ARRAY OF ARRAYS OBJECT
  json_object *jsonEdges = json_object_object_get(jsonData, "edges");
  int arraySize = json_object_array_length(jsonEdges);
  data->edges.reserve(arraySize);
  for(int i = 0; i < arraySize; ++i){
    json_object *jsonEdgesIndexes = json_object_array_get_idx(jsonEdges, i);
    int arraySize2 = json_object_array_length(jsonEdgesIndexes);
    data->edges.push_back({});
    data->edges.back().reserve(arraySize2);
    for(int j = 0; j < arraySize2; ++j){
      json_object *jsonEdgeIndex = json_object_array_get_idx(jsonEdgesIndexes, j);
      data->edges[i].push_back(json_object_get_int(jsonEdgesIndexes));
    }
  }
  // TRIANGLES ARRAY OBJECT
  json_object *jsonTriangles = json_object_object_get(jsonData, "triangles");
  
}
void Delaunay::Save(const char *path) const {
  json_object *jsonObject = json_object_new_object();
  // DATA OBJECT
  json_object *jsonData = json_object_new_object();
  json_object_object_add(jsonObject, "data", jsonData);
  // EDGES ARRAY OF ARRAYS OBJECT
  json_object *jsonEdges = json_object_new_array_ext(data.edges.size());
  json_object_object_add(jsonData, "edges", jsonEdges);
  for (int i = 0; i < data.edges.size(); ++i) {
    json_object *jsonEdgesIndexes =
        json_object_new_array_ext(data.edges[i].size());
    json_object_array_add(jsonEdges, jsonEdgesIndexes);
    for (int j = 0; j < data.edges[i].size(); ++j) {
      json_object *jsonEdgeIndex = json_object_new_int(data.edges[i][j]);
      json_object_array_add(jsonEdgesIndexes, jsonEdgeIndex);
    }
  }
  // TRIANGLES ARRAY OBJECT
  json_object *jsonTriangles = json_object_new_array_ext(data.triangles.size());
  json_object_object_add(jsonData, "triangles", jsonTriangles);
  for (int i = 0; i < data.triangles.size(); ++i) {
    json_object *jsonTriangle = json_object_new_int(data.triangles[i]);
    json_object_array_add(jsonTriangles, jsonTriangle);
  }
  // TRIANGLE ADJACENCY ARRAY OBJECT
  json_object *jsonTriangleAdjacency =
      json_object_new_array_ext(data.triangleAdjacency.size());
  json_object_object_add(jsonData, "triangleAdjacency", jsonTriangleAdjacency);
  for (int i = 0; i < data.triangleAdjacency.size(); ++i) {
    json_object *jsonTriangle = json_object_new_int(data.triangleAdjacency[i]);
    json_object_array_add(jsonTriangleAdjacency, jsonTriangle);
  }

  // Save to file
  const char *str = json_object_to_json_string(jsonObject);
  bool success = SaveFileText(path, (char *)str);
  TraceLog(LOG_INFO, "Save Delaunay:%s\nPATH:%s", success ? "SUCCESS" : "FAIL",
           path);
  // Cleanup
  json_object_put(jsonObject);
}

Delaunay::Data Delaunay::Load(IndexType pointCount) {}
void Delaunay::Save() const {}

#pragma endregion