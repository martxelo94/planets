#include "cube_sphere_generator.hpp"
#include "engine/graphics/mesh_3d.hpp"

using namespace Engine;

namespace Game {

void CubeSphereGenerator::Generate() {

    Mesh3D cube = Mesh3D::Cube({}, {1, 1, 1});
    // TODO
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