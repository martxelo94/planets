#include "delaunay.hpp"
#include "circle.hpp"
#include "core/debug.hpp"
#include "core/json_utility.hpp"
#include "defines.hpp"
#include "geometry.hpp"
#include "line_segment_2d.hpp"
#include "triangle_2d.hpp"
#include <algorithm>
#include <cassert>
#include <climits>
#include <limits>
#include <numeric>
#include <vector>

#define CONTENTION_POINT_COUNT 4

namespace Engine::Math {

#pragma region CONSTRUCTOR

Delaunay::ComparableTriangle::ComparableTriangle(IndexType index, IndexType a,
                                                 IndexType b, IndexType c)
    : triangleIndex(index)
    , orderedIndexTriangle({a, b, c}) {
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
    const std::vector<vec2> &points, IndexType refPointIdx)
    : points(points)
    , p(points[refPointIdx]) {}
bool Delaunay::DistanceComparator::operator()(IndexType a, IndexType b) const {
    float dist2a = glm::distance2(p, points[a]);
    float dist2b = glm::distance2(p, points[b]);
    return dist2a < dist2b;
}

Delaunay::AngleComparator::AngleComparator(const std::vector<vec2> &points,
                                           IndexType pointIdx)
    : points(points)
    , p(points[pointIdx]) {}
bool Delaunay::AngleComparator::operator()(IndexType a, IndexType b) const {
    vec2 vA = points[a] - p;
    float angleA = atan2f(vA.y, vA.x);
    // float angleA = vec2Angle(points[a] - p, vec2{1, 0});
    // if (angleA < 0)
    //   angleA += PI * 2;
    vec2 vB = points[b] - p;
    float angleB = atan2f(vB.y, vB.x);
    // float angleB = vec2Angle(points[b] - p, vec2{1, 0});
    // if (angleB < 0)
    //   angleB += PI * 2;
    return angleA < angleB;
}
Delaunay::Delaunay(const std::vector<vec2> &points) {
    this->points.reserve(points.size() + 4);
    this->points.resize(points.size());
    std::copy(points.cbegin(), points.cend(), this->points.begin());
}

#pragma endregion

#pragma region INCREMENTAL DELAUNAY

bool Delaunay::Incremental() {
    if (!SanityChecks())
        return false;
    AddContentionPoints();
    data.edges = AdjacencyArray(points.size(), VectorIndexType());

    IndexType i0 = (IndexType)points.size() - CONTENTION_POINT_COUNT;
    IndexType i1 = (IndexType)points.size() - CONTENTION_POINT_COUNT + 1;
    IndexType i2 = (IndexType)points.size() - CONTENTION_POINT_COUNT + 2;
    IndexType i3 = (IndexType)points.size() - CONTENTION_POINT_COUNT + 3;
    AddEdge(i0, i1);
    AddEdge(i1, i2);
    AddEdge(i2, i3);
    AddEdge(i3, i0);
    AddEdge(i0, i2);

    for (int i = points.size() - CONTENTION_POINT_COUNT - 1; i >= 0; --i) {
        bool insertionSuccess = InsertPoint(i);
        if (!insertionSuccess)
            return false;
    }
    RemoveContentionPoints();

    FixConflictingEdges(GetIntersectingEdgeIndexPairs());

    if (!CheckEdgeCorrectness())
        return false;

    return Triangulate();
}

bool Delaunay::AddEdge(IndexType pointA, IndexType pointB) {
    if (HasEdge(pointA, pointB))
        return false;
    { // Insert Point B into A

        VectorIndexType &adjacentPoints = data.edges[pointA];
        if (adjacentPoints.empty())
            adjacentPoints.push_back(pointB);
        else {
            AngleComparator comparator = AngleComparator(points, pointA);
            assert(std::find(adjacentPoints.cbegin(), adjacentPoints.cend(),
                             pointB) == adjacentPoints.cend());
            adjacentPoints.push_back(pointB);
            std::sort(adjacentPoints.begin(), adjacentPoints.end(), comparator);
        }
    }
    { // Insert Point A into B

        VectorIndexType &adjacentPoints = data.edges[pointB];
        if (adjacentPoints.empty())
            adjacentPoints.push_back(pointA);
        else {
            AngleComparator comparator = AngleComparator(points, pointB);
            assert(std::find(adjacentPoints.cbegin(), adjacentPoints.cend(),
                             pointA) == adjacentPoints.cend());
            adjacentPoints.push_back(pointA);
            std::sort(adjacentPoints.begin(), adjacentPoints.end(), comparator);
        }
    }
    return true;
}
void Delaunay::RemoveEdge(IndexType pointA, IndexType pointB) {
    VectorIndexType::const_iterator itA =
        std::find(data.edges[pointA].cbegin(), data.edges[pointA].cend(), pointB);
    assert(itA != data.edges[pointA].cend());
    data.edges[pointA].erase(itA);
    VectorIndexType::const_iterator itB =
        std::find(data.edges[pointB].cbegin(), data.edges[pointB].cend(), pointA);
    assert(itB != data.edges[pointB].cend());
    data.edges[pointB].erase(itB);
}
bool Delaunay::CheckEdgeCorrectness() const {
    for (int i = 0; i < data.edges.size(); ++i)
        if (data.edges[i].size() < 2)
            return false;
    return true;
}
bool Delaunay::HasEdge(IndexType pointA, IndexType pointB) const {
    const VectorIndexType &edgesA = data.edges[pointA];
    VectorIndexType::const_iterator itA =
        std::find(edgesA.cbegin(), edgesA.cend(), pointB);
#if DEBUG_MODE
    if (itA != edgesA.end()) {
        const VectorIndexType &edgesB = data.edges[pointB];
        VectorIndexType::const_iterator itB =
            std::find(edgesB.cbegin(), edgesB.cend(), pointA);
        assert(itB != edgesB.cend());
    }
#endif
    return itA != edgesA.cend();
}
bool Delaunay::InsertPoint(IndexType pointIdx) {
    VectorIndexType closestPoints = SortByDistance(pointIdx);
    for (int i = 0; i < closestPoints.size(); ++i) {
        IndexType closestIdx = closestPoints[i];
        TriangleIndexType enclosingTriangle =
            GetEnclosingTriangle(pointIdx, closestIdx);
        if (enclosingTriangle[0] == INVALID_VALUE) {
            continue;
        }

        AddEdge(pointIdx, enclosingTriangle[0]);
        AddEdge(pointIdx, enclosingTriangle[1]);
        AddEdge(pointIdx, enclosingTriangle[2]);

        InspectEdge(pointIdx, enclosingTriangle[0], enclosingTriangle[1]);
        InspectEdge(pointIdx, enclosingTriangle[1], enclosingTriangle[2]);
        InspectEdge(pointIdx, enclosingTriangle[2], enclosingTriangle[0]);
        return true;
    }
#if DEBUG_MODE
    debug.error("Failed to insert point %i", pointIdx);
#endif
    return false;
}

void Delaunay::InspectEdge(IndexType pointIdx, IndexType pointA,
                           IndexType pointB) {
    VectorIndexType quadPoints;
    const VectorIndexType &edgesA = data.edges[pointA];
    for (int i = 0; i < edgesA.size(); ++i) {
        if (edgesA[i] == pointIdx)
            continue;
        if (!HasEdge(pointB, edgesA[i]))
            continue;
        quadPoints.push_back((edgesA[i]));
    }
    if (quadPoints.empty())
        return;

    std::sort(quadPoints.begin(), quadPoints.end(),
              DistanceComparator(points, pointIdx));
    Circle circle =
        Circle::Circumcircle(points[pointIdx], points[pointA], points[pointB]);

    if (circle.radius2 == -1.0f) {
#if DEBUG_MODE
        debug.warning("Failed to create circumcircle with point idexes "
                      "{%i,%i,%i}. These points form a line.",
                      pointIdx, pointA, pointB);
#endif
        // RemoveEdge(pointA, pointB);
        // AddEdge(pointIdx, pointA);
        // AddEdge(pointIdx, pointB);
        // for (int i = 0; i < quadPoints.size(); ++i) {
        //   AddEdge(pointIdx, quadPoints[i]);
        //   InspectEdge(pointIdx, pointA, quadPoints[i]);
        //   InspectEdge(pointIdx, pointB, quadPoints[i]);
        // }
        return;
    }

    IndexType conflictingPoint = INVALID_VALUE;
    for (int i = 0; i < quadPoints.size(); ++i) {
        if (!circle.IsPointInside(points[quadPoints[i]]))
            continue;
        conflictingPoint = quadPoints[i];
        break;
    }
    if (conflictingPoint == INVALID_VALUE)
        return;

    RemoveEdge(pointA, pointB);
    AddEdge(pointIdx, conflictingPoint);

    InspectEdge(pointIdx, pointA, conflictingPoint);
    InspectEdge(pointIdx, conflictingPoint, pointB);
}
// Adding points from end to start (in reverse order)
std::vector<Delaunay::IndexType> Delaunay::SortByDistance(IndexType pointIdx) {
    VectorIndexType range = VectorIndexType(points.size() - (pointIdx + 1), INVALID_VALUE);
    std::iota(range.begin(), range.end(), pointIdx + 1);
    std::sort(range.begin(), range.end(), DistanceComparator(points, pointIdx));
    return range;
}
void SortTriangleCCW(std::array<vec2, 3> &triangle) {
    vec2 averagePoint = ComputeAveragePoint(triangle.data(), triangle.size());
    auto comp = [averagePoint](const vec2 &a, const vec2 &b) -> bool {
        LineSegment2D line{averagePoint, a};
        return line.IsAtLeftSide(b);
    };
    std::sort(triangle.begin(), triangle.end(), comp);
}
// TODO: assume edges sorted as a fan to improve triangle check
Delaunay::TriangleIndexType
Delaunay::GetEnclosingTriangle(IndexType pointIdx, IndexType closestIdx) {
    const VectorIndexType &closestEdges = data.edges[closestIdx];
    vec2 p = points[pointIdx];
    Triangle2D triangle;
    triangle.a = points[closestIdx];
    for (int i = 0; i < closestEdges.size(); ++i) {
        IndexType bIdx = closestEdges[i];
        IndexType cIdx = closestEdges[(i + 1) % closestEdges.size()];
        if (!HasEdge(bIdx, cIdx))
            continue;
        triangle.b = points[bIdx];
        triangle.c = points[cIdx];
        triangle.SortPointsCCW();
        bool insideTriangle = triangle.IsPointInside(p);
        if (!insideTriangle)
            continue;
        return {closestIdx, bIdx, cIdx};
    }
    return {INVALID_VALUE, INVALID_VALUE, INVALID_VALUE};
}

void Delaunay::AddContentionPoints() {
    points.reserve(points.size() + CONTENTION_POINT_COUNT);
    vec2 minBound = {std::numeric_limits<float>::max(),
                     std::numeric_limits<float>::max()};
    vec2 maxBound = {std::numeric_limits<float>::lowest(),
                     std::numeric_limits<float>::lowest()};
    for (int i = 0; i < points.size(); ++i) {
        vec2 p = points[i];
        if (minBound.x > p.x)
            minBound.x = p.x;
        if (minBound.y > p.y)
            minBound.y = p.y;
        if (maxBound.x < p.x)
            maxBound.x = p.x;
        if (maxBound.y < p.y)
            maxBound.y = p.y;
    }
    points.push_back(minBound - vec2{1.0f, 1.0f});
    points.push_back({minBound.x - 1, maxBound.y + 1});
    points.push_back(maxBound + vec2{1.0f, 1.0f});
    points.push_back({maxBound.x + 1, minBound.y - 1});
}
void Delaunay::RemoveContentionPoints() {
    VectorIndexType potentialHull;
    for (IndexType i = (IndexType)points.size() - CONTENTION_POINT_COUNT;
         i < points.size(); ++i) {
        for (IndexType j = 0; j < (IndexType)data.edges[i].size(); ++j) {
            IndexType idx = data.edges[i][j];
            if (idx >= points.size() - CONTENTION_POINT_COUNT)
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
        vec2 a = points[idx_i];
        for (int j = i + 1; j < potentialHull.size() - 1; ++j) {
            IndexType idx_j = potentialHull[j];
            vec2 b = points[idx_j];
            for (int k = j + 1; k < potentialHull.size(); ++k) {
                IndexType idx_k = potentialHull[k];
                vec2 c = points[idx_k];
                // circumcircle check
                Circle circle = Circle::Circumcircle(a, b, c);
                bool valid = false;
                for (int l = 0; l < points.size() - CONTENTION_POINT_COUNT; ++l) {
                    if (l == idx_i)
                        continue;
                    if (l == idx_j)
                        continue;
                    if (l == idx_k)
                        continue;
                    valid = !circle.IsPointInside(points[l]);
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
    for (int i = 0; i < CONTENTION_POINT_COUNT; ++i) {
        points.pop_back();
        data.edges.pop_back();
    }
}

#pragma endregion

#pragma region TRIANGULATE

bool Delaunay::Triangulate() {
#if DEBUG_MODE
    for (IndexType i = 0; i < (IndexType)data.edges.size(); ++i)
        assert(IsEdgesSortedByAngle(i) &&
               TextFormat("Point %i has not edges sorted by angle", i));
#endif
    AdjacencyMap edgeAdjacency = GetEdgeAdjacency(data.edges, points);
    if (edgeAdjacency.empty())
        return false;
    data.triangles = MakeTrianglesFromEdgeAdjacency((IndexType)data.edges.size(),
                                                    edgeAdjacency);
    data.triangleAdjacency = MakeTriangleAdjacencyFromTriangles(data.triangles);
    return true;
}
bool Delaunay::Triangulate(const AdjacencyArray &edges) {
    data.edges = edges;
    return Triangulate();
}
Delaunay::AdjacencyArray
Delaunay::MakeEdgesFromTriangles(const VectorIndexType &triangles) {
    AdjacencyMap edgeAdjacency = GetEdgeAdjacency(triangles);
    IndexType vertexCount =
        (IndexType)edgeAdjacency.size() / 2 - (IndexType)triangles.size() / 3 + 2;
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
        const std::pair<LongIndexType, IndexType> &kvp = *edgeAdjacency.begin();
        LongIndexType key = kvp.first;
        IndexType i0 = INVALID_VALUE, i1 = INVALID_VALUE, i2 = INVALID_VALUE;

        assert((edgeAdjacency.find(key) != edgeAdjacency.cend()) &&
               TextFormat("Edge %i,%i does not complete a triangle", i0, i1));

        SplitLongIndexType(key, &i0, &i1);
        i2 = kvp.second;

        triangles.push_back(i0);
        triangles.push_back(i1);
        triangles.push_back(i2);

        edgeAdjacency.erase(key);
        key = MakeLongIndexType(i1, i2);
        edgeAdjacency.erase(key);
        key = MakeLongIndexType(i2, i0);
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

        triangleAdjacency.insert({MakeLongIndexType(i0, i1), i + 2});
        triangleAdjacency.insert({MakeLongIndexType(i1, i2), i});
        triangleAdjacency.insert({MakeLongIndexType(i2, i0), i + 1});
    }
    VectorIndexType adjacencyTriangles;
    adjacencyTriangles.resize(triangles.size());
    for (int i = 0; i < triangles.size(); i += 3) {
        IndexType i0 = triangles[i];
        IndexType i1 = triangles[i + 1];
        IndexType i2 = triangles[i + 2];

        IndexType a0 = INVALID_VALUE, a1 = INVALID_VALUE, a2 = INVALID_VALUE;
        LongIndexType key = MakeLongIndexType(i1, i0);
        AdjacencyMap::const_iterator it = triangleAdjacency.find(key);
        if (it != triangleAdjacency.cend())
            a2 = it->second;
        key = MakeLongIndexType(i2, i1);
        it = triangleAdjacency.find(key);
        if (it != triangleAdjacency.cend())
            a0 = it->second;
        key = MakeLongIndexType(i0, i2);
        it = triangleAdjacency.find(key);
        if (it != triangleAdjacency.cend())
            a1 = it->second;

        adjacencyTriangles[i] = a0;
        adjacencyTriangles[i + 1] = a1;
        adjacencyTriangles[i + 2] = a2;
    }
    return adjacencyTriangles;
}
// asume que los edges ya estan ordenados en sentido anti-horario
Delaunay::VectorIndexType Delaunay::MakeTrianglesFromEdges(const AdjacencyArray& edges){
    AdjacencyMap edgeAdjacency = GetEdgeAdjacency(edges);
    return MakeTrianglesFromEdgeAdjacency(edges.size(), edgeAdjacency);
}
void AddPointIdxToAdjacencyMap(Delaunay::IndexType i, Delaunay::IndexType i0,
                               Delaunay::IndexType i1,
                               Delaunay::AdjacencyMap &edgeAdjacency) {
    Delaunay::LongIndexType key = Delaunay::MakeLongIndexType(i0, i1);
    if (edgeAdjacency.find(key) != edgeAdjacency.cend()) {
#if DEBUG_MODE
        Delaunay::IndexType containIdx = edgeAdjacency.at(key);
        debug.warning("Key (%i,%i) already exists with point %i. Can't "
                      "add for point %i",
                      i0, i1, containIdx, i);
#endif
    } else
        edgeAdjacency[key] = i;
}
Delaunay::AdjacencyMap Delaunay::GetEdgeAdjacency(const AdjacencyArray &edges, const std::vector<vec2> &points) {
    AdjacencyMap edgeAdjacency;
    for (int i = 0; i < edges.size(); ++i) {
        const VectorIndexType &iEdges = edges[i];
#if DEBUG_MODE
        if (iEdges.size() < 2) {
            debug.error("Failed %i point triangulation: Point %i should "
                        "have 2 edges at least!",
                        edges.size(), i);
            assert(false);
        }
#else
        assert((iEdges.size() >= 2));
#endif
        LineSegment2D line{points[iEdges.back()], points[iEdges.front()]};
        if (line.IsAtLeftSide(points[i])) {
            AddPointIdxToAdjacencyMap(i, edges[i].back(), edges[i].front(),
                                      edgeAdjacency);
        }
        for (int j = 0; j < edges[i].size() - 1; ++j) {
            line = {points[iEdges[j]], points[iEdges[j + 1]]};
            if (!line.IsAtLeftSide(points[i]))
                continue;
            AddPointIdxToAdjacencyMap(i, edges[i][j], edges[i][j + 1], edgeAdjacency);
        }
    }
    return edgeAdjacency;
}
// asume que los edges ya estan ordenados en sentido anti-horario
Delaunay::AdjacencyMap Delaunay::GetEdgeAdjacency(const AdjacencyArray &edges) {
    AdjacencyMap edgeAdjacency;
    for (int i = 0; i < edges.size(); ++i) {
        const VectorIndexType &iEdges = edges[i];
#if DEBUG_MODE
        if (iEdges.size() < 2) {
            debug.error("Failed %i point triangulation: Point %i should "
                        "have 2 edges at least!",
                        edges.size(), i);
            assert(false);
        }
#else
        assert((iEdges.size() >= 2));
#endif
        AddPointIdxToAdjacencyMap(i, edges[i].back(), edges[i].front(), edgeAdjacency);
        for (int j = 0; j < edges[i].size() - 1; ++j) {
            AddPointIdxToAdjacencyMap(i, edges[i][j], edges[i][j + 1], edgeAdjacency);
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
        LongIndexType key = MakeLongIndexType(i0, i1);
        edgeAdjacency[key] = i2;
        key = MakeLongIndexType(i1, i2);
        edgeAdjacency[key] = i0;
        key = MakeLongIndexType(i2, i0);
        edgeAdjacency[key] = i1;
    }
    return edgeAdjacency;
}

#pragma endregion

#pragma region UTILITY
bool Delaunay::IsEdgesSortedByAngle(IndexType pointIdx) const {
    const VectorIndexType &edges = data.edges[pointIdx];
    return std::is_sorted(edges.cbegin(), edges.cend(),
                          AngleComparator(points, pointIdx));
}
void Delaunay::SortEdgesByAngle(IndexType pointIdx) {
    std::sort(data.edges[pointIdx].begin(), data.edges[pointIdx].end(),
              AngleComparator(points, pointIdx));
}
bool Delaunay::SanityChecks() {
    if (points.size() < 3) {
        debug.error("Less than 3 points to triangulate");
        return false;
    }
    for (int i = 0; i < points.size() - 1; ++i) {
        for (int j = i + 1; j < points.size(); ++j) {
            float distSqr = glm::distance2(points[i], points[j]);
            if (!glm::epsilonEqual(distSqr, 0.0f, FLT_EPSILON))
                continue;
            debug.error(
                "Points %i and %i are too close. Triangulation may fail...", i, j);
            return false;
        }
    }
    return true;
}
bool Delaunay::IsConvexHullEdge(IndexType a, IndexType b, IndexType exclude,
                                const VectorIndexType &subset) const {
    LineSegment2D line = {points[a], points[b]};
    for (int i = 0; i < subset.size(); ++i) {
        if (subset[i] == exclude)
            continue;
        vec2 p = points[subset[i]];
        if (!line.IsAtLeftSide(p))
            return false;
    }
    return true;
}
Delaunay::LongIndexType Delaunay::CheckLineOverlap(IndexType i0, IndexType i1,
                                                   IndexType i2,
                                                   IndexType i3) const {
    const LineSegment2D l0 = {points[i0], points[i1]};
    const LineSegment2D l1 = {points[i2], points[i3]};
    const float l0Dist2 = glm::distance2(l0.start, l0.end);
    const float l1Dist2 = glm::distance2(l1.start, l1.end);
    const LineSegment2D *longSegment = &l0;
    const LineSegment2D *shortSegment = &l1;
    IndexType longIdx0 = i0, longIdx1 = i1;
    if (l0Dist2 < l1Dist2) {
        longSegment = &l1;
        shortSegment = &l0;
        longIdx0 = i2;
        longIdx1 = i3;
    }
    const vec2 segmentDiff = longSegment->end - longSegment->start;
    const float dist2 = glm::length2(segmentDiff);
    assert(!glm::epsilonEqual(dist2, 0.0f, FLT_EPSILON));
    const float invDist2 = 1.0f / dist2;
    const float t =
        glm::dot(shortSegment->start - longSegment->start, segmentDiff) *
        invDist2;
    const float u =
        glm::dot(shortSegment->end - longSegment->start, segmentDiff) * invDist2;
    if (t > 1 && u > 1)
        return LONG_INVALID_VALUE;
    if (t < 0 && u < 0)
        return LONG_INVALID_VALUE;
    return MakeLongIndexType(longIdx0, longIdx1);
}
bool Delaunay::CheckCoCircularity(IndexType i0, IndexType i1, IndexType i2,
                                  IndexType i3) const {
    Circle circle = Circle::Circumcircle(points[i0], points[i1], points[i2]);
    if (circle.radius2 != -1.0f) {
        // at this assume it is cocircular
        const float dist2 = glm::distance2(circle.center, points[i3]);
        if (glm::epsilonEqual(dist2, circle.radius2, FLT_EPSILON))
            return false;
        return true;
    }
    circle = Circle::Circumcircle(points[i0], points[i1], points[i3]);
    if (circle.radius2 != -1.0f) {
        // at this assume it is cocircular
        const float dist2 = glm::distance2(circle.center, points[i2]);
        if (glm::epsilonEqual(dist2, circle.radius2, FLT_EPSILON))
            return false;
        return true;
    }
    return false;
}
void Delaunay::FixConflictingEdges(
    const std::vector<std::pair<LongIndexType, LongIndexType>>
        &intersectingEdges) {
    for (int i = 0; i < intersectingEdges.size(); ++i) {
        IndexType i0, i1, i2, i3;
        SplitLongIndexType(intersectingEdges[i].first, &i0, &i1);
        if (!HasEdge(i0, i1))
            continue;
        SplitLongIndexType(intersectingEdges[i].second, &i2, &i3);
        if (!HasEdge(i2, i3))
            continue;

        bool isCoCircular = CheckCoCircularity(i0, i1, i2, i3);
        if (isCoCircular) {
            RemoveEdge(i2, i3);
            continue;
        }
        LongIndexType longestCoLinearEdge = CheckLineOverlap(i0, i1, i2, i3);
        if (longestCoLinearEdge != LONG_INVALID_VALUE) {
            SplitLongIndexType(longestCoLinearEdge, &i2, &i3);
            RemoveEdge(i2, i3);
            continue;
        }
        // no deberia llegar aqui,
        // las aristas conflictivas deberian surgir
        // por co-circularidad o co-linearidad
        assert(false);
    }
}
Delaunay::VectorLongIndexType Delaunay::GetLongIndexEdges() const {
    VectorLongIndexType edges;
    edges.reserve(data.edges.size() * 3); // mas o menos este size
    for (int i = 0; i < data.edges.size(); ++i) {
        IndexType i0 = i;
        for (int j = 0; j < data.edges[i].size(); ++j) {
            IndexType i1 = data.edges[i][j];
            LongIndexType i0i1 = MakeLongIndexType(i0, i1);
            LongIndexType i1i0 = MakeLongIndexType(i1, i0);
            if (std::find(edges.cbegin(), edges.cend(), i0i1) != edges.cend())
                continue;
            if (std::find(edges.cbegin(), edges.cend(), i1i0) != edges.cend())
                continue;
            edges.push_back(i0i1);
        }
    }
    return edges;
}
std::vector<std::pair<Delaunay::LongIndexType, Delaunay::LongIndexType>>
Delaunay::GetIntersectingEdgeIndexPairs(
    const VectorLongIndexType &longIndexEdges) const {
    std::vector<std::pair<LongIndexType, LongIndexType>> intersectingEdgePairs;
    // comprobar intersecciones
    for (int i = 0; i < longIndexEdges.size() - 1; ++i) {
        for (int j = i + 1; j < longIndexEdges.size(); ++j) {
            IndexType i0, i1, i2, i3;
            SplitLongIndexType(longIndexEdges[i], &i0, &i1);
            SplitLongIndexType(longIndexEdges[j], &i2, &i3);
            if (i0 == i2)
                continue;
            if (i0 == i3)
                continue;
            if (i1 == i2)
                continue;
            if (i1 == i3)
                continue;
            LineSegment2D l0 = {points[i0], points[i1]};
            LineSegment2D l1 = {points[i2], points[i3]};
            vec2 intersection;
            bool result = l0.Intersection(l1, &intersection);
            if (!result)
                continue;
            intersectingEdgePairs.push_back({longIndexEdges[i], longIndexEdges[j]});
        }
    }
    return intersectingEdgePairs;
}
std::vector<std::pair<Delaunay::LongIndexType, Delaunay::LongIndexType>>
Delaunay::GetIntersectingEdgeIndexPairs() const {
    VectorLongIndexType longIndexEdges = GetLongIndexEdges();
    std::vector<std::pair<LongIndexType, LongIndexType>> intersectingEdgePairs;

    // comprobar intersecciones
    for (int i = 0; i < longIndexEdges.size() - 1; ++i) {
        for (int j = i + 1; j < longIndexEdges.size(); ++j) {
            IndexType i0, i1, i2, i3;
            SplitLongIndexType(longIndexEdges[i], &i0, &i1);
            SplitLongIndexType(longIndexEdges[j], &i2, &i3);
            if (i0 == i2)
                continue;
            if (i0 == i3)
                continue;
            if (i1 == i2)
                continue;
            if (i1 == i3)
                continue;
            LineSegment2D l0 = {points[i0], points[i1]};
            LineSegment2D l1 = {points[i2], points[i3]};
            vec2 intersection;
            bool result = l0.Intersection(l1, &intersection);
            if (!result)
                continue;
            intersectingEdgePairs.push_back({longIndexEdges[i], longIndexEdges[j]});
        }
    }
    return intersectingEdgePairs;
}
Delaunay::LongIndexType Delaunay::MakeLongIndexType(IndexType a, IndexType b) {
    LongIndexType key = (((LongIndexType)a) << (sizeof(IndexType) * CHAR_BIT)) |
                        ((LongIndexType)b);
    return key;
}
void Delaunay::SplitLongIndexType(LongIndexType l, IndexType *a, IndexType *b) {
    *a = (IndexType)(l >> (sizeof(IndexType) * CHAR_BIT));
    *b = (IndexType)l;
}
const Delaunay::Data &Delaunay::GetData() const { return data; }
const std::vector<vec2> &Delaunay::GetPoints() const { return points; }
#pragma endregion

#pragma region SAVE/LOAD

void Delaunay::Data::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(edges)], edges);
    JsonUtility::FromJson(jsonObject[VAR_NAME(triangles)], triangles);
    JsonUtility::FromJson(jsonObject[VAR_NAME(triangleAdjacency)],
                          triangleAdjacency);
}
Json::Value Delaunay::Data::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(edges)] = JsonUtility::ToJson(edges);
    jsonObject[VAR_NAME(triangles)] = JsonUtility::ToJson(triangles);
    jsonObject[VAR_NAME(triangleAdjacency)] =
        JsonUtility::ToJson(triangleAdjacency);
    return jsonObject;
}

bool Delaunay::Data::FromFile(const char *path) {
    Json::Value jsonObject = JsonUtility::FromFile(path);
    if (jsonObject.isNull())
        return false;
    FromJson(jsonObject);
    return true;
}
bool Delaunay::Data::ToFile(const char *path) const {
    Json::Value jsonObject = ToJson();
    return JsonUtility::ToFile(path, jsonObject);
}
#pragma endregion
} // namespace Engine::Math
