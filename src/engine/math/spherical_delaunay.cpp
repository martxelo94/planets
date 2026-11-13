#include "spherical_delaunay.hpp"
#include "core/debug.hpp"
#include "defines.hpp"
#include "plane.hpp"
#include <algorithm>
#include <glm/gtx/vector_angle.hpp>
#include <numeric>

namespace Engine::Math {

#pragma region CONSTRUCTOR
SphericalDelaunay::SphericalDelaunay(const std::vector<vec3> &points3D)
    : points3D(points3D)
    , Delaunay(StereographicsProjectionFromLastPoint(points3D)) {}
#pragma endregion
#pragma region TRIANGULATION
bool SphericalDelaunay::Incremental() {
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
                                        AdjacencyMap &edgeAdjacency) {
    IndexType idx1 = (currentIdx + 1) % 3;
    IndexType idx2 = (currentIdx + 2) % 3;
    LongIndexType key =
        MakeLongIndexType(lastPointIdx, data.triangles[triIdx + idx1]);
    auto it = edgeAdjacency.find(key);
    if (it != edgeAdjacency.cend()) {
#if DEBUG_MODE
        debug.warning("Key1 already exists. Key {%i,%i}", lastPointIdx,
                      data.triangles[triIdx + idx1]);
#endif
    } else {
        edgeAdjacency[key] = triangleCount;
    }
    key = MakeLongIndexType(data.triangles[triIdx + idx2], lastPointIdx);
    it = edgeAdjacency.find(key);
    if (it != edgeAdjacency.cend()) {
#if DEBUG_MODE
        debug.warning("Key2 already exists. Key {%i,%i}",
                      data.triangles[triIdx + idx2], lastPointIdx);
#endif
    } else {
        edgeAdjacency[key] = triangleCount;
    }
    data.triangleAdjacency[triIdx + currentIdx] = triangleCount;

    data.triangles[triangleCount + currentIdx] = lastPointIdx;
    // swap para que sea ccw
    data.triangles[triangleCount + idx2] = data.triangles[triIdx + idx1];
    data.triangles[triangleCount + idx1] = data.triangles[triIdx + idx2];

    data.triangleAdjacency[triangleCount + currentIdx] = triIdx;

    AddEdge(lastPointIdx, data.triangles[triIdx + idx1]);
    AddEdge(lastPointIdx, data.triangles[triIdx + idx2]);
}

void SphericalDelaunay::TriangulateLastPoint() {
    IndexType lastPointIdx = (IndexType)points3D.size() - 1;
    VectorIndexType openTriangles;
    openTriangles.reserve(9); // asume the maximum edges at polygon hull
    for (int i = 0; i < data.triangleAdjacency.size(); i += 3) {
        if (data.triangleAdjacency[i + 0] != INVALID_VALUE &&
            data.triangleAdjacency[i + 1] != INVALID_VALUE &&
            data.triangleAdjacency[i + 2] != INVALID_VALUE)
            continue;
        openTriangles.push_back(i);
    }
    IndexType lastTriIdx = (IndexType)data.triangles.size();
    IndexType triangleCount = lastTriIdx;
    // expand array
    data.triangles.resize(data.triangles.size() + openTriangles.size() * 3, INVALID_VALUE);
    data.triangleAdjacency.resize(data.triangles.size(), INVALID_VALUE);
    data.edges.push_back({});

    AdjacencyMap edgeTriangles;
    for (int i = 0; i < openTriangles.size(); ++i) {
        int triIdx = openTriangles[i];
        for (int j = 0; j < 3; ++j) {
            if (data.triangleAdjacency[triIdx + j] != INVALID_VALUE)
                continue;
            ConnectTriangle(triangleCount, lastPointIdx, triIdx, j, edgeTriangles);
        }
        triangleCount += 3;
    }
    for (int i = lastTriIdx; i < triangleCount; i += 3) {
        for (int j = 0; j < 3; ++j) {
            if (data.triangleAdjacency[i + j] != INVALID_VALUE)
                continue;
            data.triangleAdjacency[i + j] =
                edgeTriangles[MakeLongIndexType(lastPointIdx, data.triangles[i + j])];
        }
    }
#if DEBUG_MODE
    if (data.edges.back().size() != openTriangles.size()) {
        debug.error("Last point edges: %i does not match with open triangles %i",
                    data.edges.back().size(), openTriangles.size());
    }
    for (int i = 0; i < data.triangleAdjacency.size(); ++i) {
        if (data.triangleAdjacency[i] == INVALID_VALUE) {
            debug.error("Triangle %i missing adjacency!", i);
        }
    }
#endif
}
#pragma endregion
#pragma region UTILITY
std::vector<vec2> SphericalDelaunay::StereographicsProjectionFromLastPoint(const std::vector<vec3> &points3D) {
    std::vector<vec2> points2D;
    points2D.resize(points3D.size() - 1);
    const vec3 polePoint = glm::normalize(points3D.back());
    vec3 up = {0, 1, 0};
    vec3 poleXdown = glm::cross(polePoint, up);
    if (glm::epsilonEqual(glm::length2(poleXdown), 0.0f, FLT_EPSILON)) {
        up = {0, 0, 1};
        poleXdown = glm::cross(polePoint, up);
    }
    assert(!glm::epsilonEqual(glm::length2(poleXdown), 0.0f, FLT_EPSILON));
    quat rotProjection;
    rotProjection.x = poleXdown.x;
    rotProjection.y = poleXdown.y;
    rotProjection.z = poleXdown.z;
    rotProjection.w = 1.0f + glm::dot(polePoint, up);
    rotProjection = glm::normalize(rotProjection);

    float radius = glm::length(points3D.back());
    for (int i = 0; i < points2D.size(); ++i) {
        vec3 p = rotProjection * points3D[i];
        // vec3 p = rotProjection * points3D[i]; // TODO: COMPROBAR ORDEN DE
        // ROTACION CORRECTO!!!
        points2D[i] = {p.x / (radius - p.y), p.z / (radius - p.y)};
    }
    return points2D;
}

void SphericalDelaunay::OrderAllEdges() {
    for (int i = 0; i < points3D.size(); ++i)
        OrderEdges(i);
}

void SphericalDelaunay::OrderEdges(IndexType pointIdx) {
    vec3 origin = points3D[pointIdx];
    vec3 normal = glm::normalize(origin);
    std::vector<vec3> projectedPoints =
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

std::vector<vec3> SphericalDelaunay::ProjectPointsInPlaneFromPointIdx(
    IndexType pointIdx, vec3 origin, vec3 normal) const {
    Plane plane(normal, origin);
    std::vector<vec3> projectedPoints;
    projectedPoints.resize(data.edges[pointIdx].size());
    for (int i = 0; i < projectedPoints.size(); ++i) {
        vec3 p = points3D[data.edges[pointIdx][i]];
        projectedPoints[i] = plane.ProjectPoint(p);
    }
    return projectedPoints;
}

SphericalDelaunay::AngleComparator::AngleComparator(
    const std::vector<vec3> &points, vec3 p, vec3 lp, vec3 axis)
    : points(points)
    , p(p)
    , lp(lp)
    , axis(axis) {}

bool SphericalDelaunay::AngleComparator::operator()(IndexType a,
                                                    IndexType b) const {
    float angleA = glm::angle(points[a] - p, lp);
    float angleB = glm::angle(points[b] - p, lp);
    return angleA < angleB;
}
#pragma endregion
} // namespace Engine::Math