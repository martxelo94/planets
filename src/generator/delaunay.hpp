#ifndef DELAUNAY_H
#define DELAUNAY_H

#include <array>
#include <map>
#include <raylib.h>
#include <raymath.h>
#include <string>
#include <vector>

#include "../utility/json_utility.hpp"

class Delaunay {
#pragma region DATA
public:
  typedef short IndexType;
  typedef long int AdjacencyMapKeyType;
  typedef std::map<AdjacencyMapKeyType, IndexType> AdjacencyMap;
  typedef std::vector<IndexType> VectorIndexType;
  typedef std::vector<VectorIndexType> AdjacencyArray;
  typedef std::array<IndexType, 3> Triangle;
  struct Data {
    AdjacencyArray edges;
    VectorIndexType triangles;
    VectorIndexType triangleAdjacency;

    JSON_PARSE_DECL(Data)
  };

private:
  struct ComparableTriangle {
  private:
    Triangle orderedIndexTriangle;

  public:
    IndexType triangleIndex;
    ComparableTriangle(IndexType index, IndexType a, IndexType b, IndexType c);
    bool operator<(const ComparableTriangle &other) const;
  };
  struct DistanceComparator {
    const std::vector<Vector2> &points;
    const Vector2 p;
    DistanceComparator(const std::vector<Vector2> &points,
                       IndexType refPointIdx);
    bool operator()(IndexType a, IndexType b) const;
  };
  struct AngleComparator {
    const std::vector<Vector2> &points;
    Vector2 p, lp;
    int dir = 0;
    AngleComparator(const std::vector<Vector2> &points, Vector2 p, Vector2 lp,
                    bool clockwise = false);
    bool operator()(IndexType a, IndexType b) const;
  };

protected:
  Data data;

private:
  std::vector<Vector2> points;
#pragma endregion

#pragma region CONSTRUCTOR

public:
  Delaunay(const std::vector<Vector2> &points);

#pragma endregion

#pragma region INCREMENTAL DELAUNAY

public:
  bool Incremental();

protected:
  void AddEdge(IndexType pointA, IndexType pointB);

private:
  bool InsertPoint(IndexType pointIdx);
  void InspectEdge(IndexType pointIdx, IndexType pointA, IndexType pointB);
  VectorIndexType SortByDistance(IndexType pointIdx);
  Triangle GetEnclosingTriangle(IndexType pointIdx, IndexType closestIdx);
  void AddContentionPoints();
  void RemoveContentionPoints();
#pragma endregion

#pragma region TRIANGULATE
private:
  bool Triangulate();

public:
  static AdjacencyArray
  MakeEdgesFromTriangles(const VectorIndexType &triangles);
  static VectorIndexType
  MakeTrianglesFromEdgeAdjacency(IndexType vertexCount,
                                 AdjacencyMap &edgeAdjacency);
  static VectorIndexType
  MakeTriangleAdjacencyFromTriangles(const VectorIndexType &triangles);

private:
  static AdjacencyMap GetEdgeAdjacency(const AdjacencyArray &edges);
  static AdjacencyMap GetEdgeAdjacency(const VectorIndexType &triangles);
#pragma endregion

#pragma region UTILITY
private:
  void SortEdgesByAngle(IndexType pointIdx);
  bool SanityChecks();
  bool IsConvexHullEdge(IndexType a, IndexType b, IndexType exclude,
                        const VectorIndexType &subset) const;

public:
  static AdjacencyMapKeyType AdjacencyKey(IndexType a, IndexType b);
  static void SplitLong(AdjacencyMapKeyType l, IndexType *a, IndexType *b);
  const Data &GetData() const;
#pragma endregion

#pragma region SAVE/LOAD
private:
  static std::string GetDataPath(IndexType pointCount);
  static bool Load(const char *path, Data *data);
  void Save(const char *path) const;

public:
  static Data Load(IndexType pointCount);
  void Save() const;
#pragma endregion
};

#endif
