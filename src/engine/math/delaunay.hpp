#ifndef DELAUNAY_H
#define DELAUNAY_H

#include <array>
#include <map>
#include <string>
#include <vector>

#include "core/json_utility.hpp"
#include "types.hpp"

namespace Engine::Math {

class Delaunay {
#pragma region DATA
public:
    typedef uint32_t IndexType;
    typedef uint64_t LongIndexType; // twice the bytes of IndexType
    typedef std::vector<LongIndexType> VectorLongIndexType;
    typedef std::map<LongIndexType, IndexType> AdjacencyMap;
    typedef std::vector<IndexType> VectorIndexType;
    typedef std::vector<VectorIndexType> AdjacencyArray;
    typedef std::array<IndexType, 3> TriangleIndexType;

    struct Data {
        AdjacencyArray edges;
        VectorIndexType triangles;
        VectorIndexType triangleAdjacency;

        JSON_PARSE_DECL
        JSON_FILE_IO_DECL
    };

protected:
    const static IndexType INVALID_VALUE = -1;
    const static LongIndexType LONG_INVALID_VALUE = -1;

private:
    struct ComparableTriangle {
    private:
        TriangleIndexType orderedIndexTriangle;

    public:
        IndexType triangleIndex;
        ComparableTriangle(IndexType index, IndexType a, IndexType b, IndexType c);
        bool operator<(const ComparableTriangle &other) const;
    };
    struct DistanceComparator {
        const std::vector<vec2> &points;
        const vec2 p;
        DistanceComparator(const std::vector<vec2> &points, IndexType refPointIdx);
        bool operator()(IndexType a, IndexType b) const;
    };
    struct AngleComparator {
        const std::vector<vec2> &points;
        const vec2 p;
        AngleComparator(const std::vector<vec2> &points, IndexType pointIdx);
        bool operator()(IndexType a, IndexType b) const;
    };

protected:
    Data data;

private:
    std::vector<vec2> points;
#pragma endregion

#pragma region CONSTRUCTOR

public:
    Delaunay(const std::vector<vec2> &points);

#pragma endregion

#pragma region INCREMENTAL DELAUNAY

public:
    bool Incremental();

protected:
    bool HasEdge(IndexType pointA, IndexType pointB) const;

private:
    bool AddEdge(IndexType pointA, IndexType pointB);
    void RemoveEdge(IndexType pointA, IndexType pointB);
    bool CheckEdgeCorrectness() const;

    bool InsertPoint(IndexType pointIdx);
    void InspectEdge(IndexType pointIdx, IndexType pointA, IndexType pointB);
    VectorIndexType SortByDistance(IndexType pointIdx);
    TriangleIndexType GetEnclosingTriangle(IndexType pointIdx,
                                           IndexType closestIdx);
    void AddContentionPoints();
    void RemoveContentionPoints();
#pragma endregion

#pragma region TRIANGULATE
private:
    bool Triangulate();

public:
    bool Triangulate(const AdjacencyArray &edges);
    static AdjacencyArray MakeEdgesFromTriangles(const VectorIndexType &triangles);
    static VectorIndexType MakeTrianglesFromEdgeAdjacency(IndexType vertexCount,
                                                   AdjacencyMap &edgeAdjacency);
    static VectorIndexType MakeTriangleAdjacencyFromTriangles(const VectorIndexType &triangles);
    static VectorIndexType MakeTrianglesFromEdges(const AdjacencyArray& edges);

private:
    static AdjacencyMap GetEdgeAdjacency(const AdjacencyArray &edges, const std::vector<vec2>& points);
    static AdjacencyMap GetEdgeAdjacency(const AdjacencyArray &edges);
    static AdjacencyMap GetEdgeAdjacency(const VectorIndexType &triangles);
#pragma endregion

#pragma region UTILITY
private:
    bool IsEdgesSortedByAngle(IndexType pointIdx) const;
    void SortEdgesByAngle(IndexType pointIdx);
    bool SanityChecks();
    bool IsConvexHullEdge(IndexType a, IndexType b, IndexType exclude,
                          const VectorIndexType &subset) const;
    LongIndexType CheckLineOverlap(IndexType i0, IndexType i1, IndexType i2,
                                   IndexType i3) const;
    bool CheckCoCircularity(IndexType i0, IndexType i1, IndexType i2,
                            IndexType i3) const;
    void
    FixConflictingEdges(const std::vector<std::pair<LongIndexType, LongIndexType>>
                            &intersectingEdges);

public:
    VectorLongIndexType GetLongIndexEdges() const;
    std::vector<std::pair<LongIndexType, LongIndexType>>
    GetIntersectingEdgeIndexPairs(
        const VectorLongIndexType &longIndexEdges) const;
    std::vector<std::pair<LongIndexType, LongIndexType>>
    GetIntersectingEdgeIndexPairs() const;
    static LongIndexType MakeLongIndexType(IndexType a, IndexType b);
    static void SplitLongIndexType(LongIndexType l, IndexType *a, IndexType *b);
    const Data &GetData() const;
    const std::vector<vec2> &GetPoints() const;
#pragma endregion
};

} // namespace Engine::Math
#endif
