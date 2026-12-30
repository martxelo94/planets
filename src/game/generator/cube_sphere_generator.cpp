#include "cube_sphere_generator.hpp"
#include "engine/graphics/mesh_3d.hpp"
#include "engine/math/types.hpp"

using namespace Engine;

namespace Game {

void CubeSphereGenerator::Generate() {

    points = GeneratePoints();
    // connect edges
}

std::vector<Engine::vec3> CubeSphereGenerator::GeneratePoints() const {

    const size_t faceVtxCount = glm::pow(faceGridSize, 2);
    const size_t faceCount = 6;
    std::vector<vec3> positions(faceVtxCount * faceCount);
    const float cellSize = radius / faceGridSize;
    const float halfCellSize = cellSize * 0.5f;
    const float cellOffset = halfCellSize - (cellSize * float(faceGridSize) * 0.5f);
    const vec3 normals[faceCount] = {
        {1, 0, 0}, {-1, 0, 0}, // +X, -X
        {0, 1, 0},
        {0, -1, 0}, // +Y, -Y
        {0, 0, 1},
        {0, 0, -1} // +Z, -Z
    };
    const vec3 defaultDirection = {0, 0, 1};

    for (size_t face = 0; face < faceCount; ++face) {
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