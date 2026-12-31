#include "cube_sphere_generator.hpp"
#include "engine/graphics/mesh_3d.hpp"
#include "engine/math/types.hpp"
#include "math/delaunay.hpp"

#define CUBE_FACE_COUNT 6
#define CUBE_EDGE_COUNT 12

using namespace Engine;

namespace Game {

namespace {
enum Side : uint8_t { BOTTOM,
                      RIGHT,
                      TOP,
                      LEFT,
                      Count };
typedef std::pair<uint8_t, Side> CubeEdge;
} // namespace

void CubeSphereGenerator::Generate() {

    points = GeneratePoints();
}

std::vector<Engine::vec3> CubeSphereGenerator::GeneratePoints() const {

    const size_t faceVtxCount = glm::pow(faceGridSize, 2);
    std::vector<vec3> positions(faceVtxCount * CUBE_FACE_COUNT);
    const float cellSize = radius / faceGridSize;
    const float halfCellSize = cellSize * 0.5f;
    const float cellOffset = halfCellSize - (cellSize * float(faceGridSize) * 0.5f);
    const vec3 normals[CUBE_FACE_COUNT] = {
        {1, 0, 0}, {-1, 0, 0}, // +X, -X
        {0, 1, 0},
        {0, -1, 0}, // +Y, -Y
        {0, 0, 1},
        {0, 0, -1} // +Z, -Z
    };
    const vec3 defaultDirection = {0, 0, 1};

    for (size_t face = 0; face < CUBE_FACE_COUNT; ++face) {
        const quat rotation = glm::rotation(defaultDirection, normals[face]);
        const vec3 center = normals[face] * radius * 0.5f;
        const mat4 transform = glm::translate(center) * mat4(rotation);
        const size_t idxOffset = face * faceVtxCount;
        for (size_t y = 0; y < faceGridSize; ++y) {
            const size_t rowIdx = idxOffset + y * faceGridSize;
            const float yPos = cellOffset + cellSize * y;
            for (size_t x = 0; x < faceGridSize; ++x) {
                const size_t idx = rowIdx + x;
                const float xPos = cellOffset + cellSize * x;
                vec4 p = {xPos, yPos, 0, 1};
                p = transform * p;
                positions[idx] = vec3{p};
            }
        }
    }
    return positions;
}
Engine::Math::Delaunay::AdjacencyArray CubeSphereGenerator::GenerateEdges() const {
    const size_t faceVtxCount = glm::pow(faceGridSize, 2);
    Math::Delaunay::AdjacencyArray edges(faceVtxCount * CUBE_FACE_COUNT, Math::Delaunay::VectorIndexType(6, 0));
    const size_t idxOffset[Side::Count] = {
        0, size_t(faceGridSize) - 1, size_t(faceGridSize) * (size_t(faceGridSize) - 1), 0};
    const size_t idxStep[Side::Count] = {
        1, faceGridSize, 1, faceGridSize};
    const size_t edgeAdjacencyOffsets[CUBE_FACE_COUNT][Side::Count]{{
                                                                        3 * faceVtxCount + idxOffset[Side::RIGHT] + (faceVtxCount - 1),
                                                                        5 * faceVtxCount + idxOffset[Side::LEFT],
                                                                        2 * faceVtxCount + idxOffset[Side::RIGHT],
                                                                        4 * faceVtxCount + idxOffset[Side::RIGHT],
                                                                    },
                                                                    {

                                                                        3 * faceVtxCount + idxOffset[Side::LEFT],
                                                                        4 * faceVtxCount + idxOffset[Side::LEFT],
                                                                        2 * faceVtxCount + idxOffset[Side::LEFT] + (faceVtxCount - faceGridSize),
                                                                        5 * faceVtxCount + idxOffset[Side::RIGHT],
                                                                    },
                                                                    {

                                                                        4 * faceVtxCount + idxOffset[Side::TOP],
                                                                        0 * faceVtxCount + idxOffset[Side::TOP],
                                                                        5 * faceVtxCount + idxOffset[Side::TOP] + (faceVtxCount - 1),
                                                                        1 * faceVtxCount + idxOffset[Side::TOP],
                                                                    },
                                                                    {

                                                                        5 * faceVtxCount + idxOffset[Side::BOTTOM] + (faceGridSize - 1),
                                                                        0 * faceVtxCount + idxOffset[Side::BOTTOM] + (faceGridSize - 1),
                                                                        4 * faceVtxCount + idxOffset[Side::BOTTOM],
                                                                        1 * faceVtxCount + idxOffset[Side::BOTTOM],
                                                                    },
                                                                    {

                                                                        3 * faceVtxCount + idxOffset[Side::TOP],
                                                                        0 * faceVtxCount + idxOffset[Side::LEFT],
                                                                        2 * faceVtxCount + idxOffset[Side::BOTTOM],
                                                                        1 * faceVtxCount + idxOffset[Side::RIGHT],
                                                                    },
                                                                    {

                                                                        3 * faceVtxCount + idxOffset[Side::BOTTOM] + (faceGridSize - 1),
                                                                        1 * faceVtxCount + idxOffset[Side::LEFT] + (faceVtxCount - 1),
                                                                        2 * faceVtxCount + idxOffset[Side::TOP],
                                                                        0 * faceVtxCount + idxOffset[Side::RIGHT]}};

    const size_t edgeAdjacencySteps[CUBE_FACE_COUNT][Side::Count]{{
                                                                      -idxStep[Side::RIGHT],
                                                                      idxStep[Side::LEFT],
                                                                      idxStep[Side::RIGHT],
                                                                      idxStep[Side::RIGHT],
                                                                  },
                                                                  {

                                                                      idxStep[Side::LEFT],
                                                                      idxStep[Side::LEFT],
                                                                      -idxStep[Side::LEFT],
                                                                      idxStep[Side::RIGHT],
                                                                  },
                                                                  {

                                                                      idxStep[Side::TOP],
                                                                      idxStep[Side::TOP],
                                                                      -idxStep[Side::TOP],
                                                                      idxStep[Side::TOP],
                                                                  },
                                                                  {

                                                                      -idxStep[Side::BOTTOM],
                                                                      -idxStep[Side::BOTTOM],
                                                                      idxStep[Side::BOTTOM],
                                                                      idxStep[Side::BOTTOM],
                                                                  },
                                                                  {

                                                                      idxStep[Side::TOP],
                                                                      idxStep[Side::LEFT],
                                                                      idxStep[Side::BOTTOM],
                                                                      idxStep[Side::RIGHT],
                                                                  },
                                                                  {

                                                                      -idxStep[Side::BOTTOM],
                                                                      idxStep[Side::LEFT],
                                                                      -idxStep[Side::TOP],
                                                                      idxStep[Side::RIGHT]}};
    for (size_t i = 0; i < CUBE_EDGE_COUNT; ++i) {
        const size_t faceOffset = i * faceVtxCount;
        // puntos de las caras
        for (size_t y = 1; y < faceGridSize - 1; ++y) {
            const size_t rowOffset = y * faceGridSize + faceOffset;
            const size_t topRowIdx = rowOffset + faceGridSize;
            const size_t botRowIdx = rowOffset - faceGridSize;
            for (size_t x = 1; x < faceGridSize - 1; ++x) {
                const size_t idx = rowOffset + x;
                edges[idx][0] = botRowIdx + x;
                edges[idx][1] = idx + 1;
                edges[idx][2] = topRowIdx + x + 1;
                edges[idx][3] = topRowIdx + x;
                edges[idx][4] = idx - 1;
                edges[idx][5] = botRowIdx + x - 1;
            }
        }
        // aristas
        for (size_t j = 0; j < Side::Count; ++j) {
            const size_t rowOffset = idxOffset[j] + faceOffset;
            const size_t rowStep = idxStep[j];
            const size_t adjacentOffset = edgeAdjacencyOffsets[i][j];
            const size_t adjacentStep = edgeAdjacencySteps[i][j];
            for (size_t x = 1; x < faceGridSize - 1; ++x) {
                const size_t idx = rowOffset + rowStep * x;
                for(size_t k = 0; k < j; ++k){
                    edges[idx][k] = faceOffset + idxOffset[k] + idxStep[k] * x;
                }
                // MAAAAL: cuidado con los edges diagonales!!!!
                edges[idx][j] = adjacentOffset + adjacentStep * x;
                for(size_t k = j + 1; k < 6; ++k){
                    edges[idx][k] = faceOffset + idxOffset[k] + idxStep[k] * x;
                }
            }
        }
        // esquinas
        edges[faceOffset][]
    }
    // aristas
    for (size_t i = 0; i < CUBE_EDGE_COUNT; ++i) {
        const size_t faceOffset = i * faceVtxCount;
        
    }
    // esquinas
    
    return edges;
}

#pragma region JSON

#pragma endregion
Json::Value CubeSphereGenerator::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(faceGridSize)] = JsonUtility::ToJson(faceGridSize);
    jsonObject[VAR_NAME(radius)] = JsonUtility::ToJson(radius);
    jsonObject[VAR_NAME(randomPointMoveScale)] = JsonUtility::ToJson(randomPointMoveScale);
    jsonObject[VAR_NAME(randomizeEdges)] = JsonUtility::ToJson(randomizeEdges);
    jsonObject[VAR_NAME(edgeCountRange)] = JsonUtility::ToJson(edgeCountRange);
    return jsonObject;
}
void CubeSphereGenerator::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(faceGridSize)], faceGridSize);
    JsonUtility::FromJson(jsonObject[VAR_NAME(radius)], radius);
    JsonUtility::FromJson(jsonObject[VAR_NAME(randomPointMoveScale)], randomPointMoveScale);
    JsonUtility::FromJson(jsonObject[VAR_NAME(randomizeEdges)], randomizeEdges);
    JsonUtility::FromJson(jsonObject[VAR_NAME(edgeCountRange)], edgeCountRange);
}
#pragma region EDITOR
void CubeSphereGenerator::Edit() {
    IMGUI_UTILITY_EDIT_JSON("CubeSphereGenerator")
}
#pragma endregion
} // namespace Game