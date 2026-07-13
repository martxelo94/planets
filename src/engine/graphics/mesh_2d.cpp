#include "mesh_2d.hpp"
#include "engine/defines.hpp"
#include "engine/graphics/types.hpp"

namespace Engine {
bool Mesh2D::Validate() const {
    const size_t vertexCount = positions.size();
    if (vertexCount == 0)
        return false;
    if (!uvs.empty() && uvs.size() != vertexCount)
        return false;
    if (!colors.empty() && colors.size() != vertexCount)
        return false;
    if (!boneWeights.empty() && boneWeights.size() != vertexCount)
        return false;
    if (!boneIndices.empty() && boneIndices.size() != vertexCount)
        return false;
    // if (indices.empty())
    //     return false;
    return true;
}

Json::Value Mesh2D::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(positions)] = JsonUtility::ToJson(positions);
    jsonObject[VAR_NAME(uvs)] = JsonUtility::ToJson(uvs);
    jsonObject[VAR_NAME(colors)] = JsonUtility::ToJson(colors);
    jsonObject[VAR_NAME(boneWeights)] = JsonUtility::ToJson(boneWeights);
    jsonObject[VAR_NAME(boneIndices)] = JsonUtility::ToJson(boneIndices);
    jsonObject[VAR_NAME(indices)] = JsonUtility::ToJson(indices);
    return jsonObject;
}
void Mesh2D::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(positions)], positions);
    JsonUtility::FromJson(jsonObject[VAR_NAME(uvs)], uvs);
    JsonUtility::FromJson(jsonObject[VAR_NAME(colors)], colors);
    JsonUtility::FromJson(jsonObject[VAR_NAME(boneWeights)], boneWeights);
    JsonUtility::FromJson(jsonObject[VAR_NAME(boneIndices)], boneIndices);
    JsonUtility::FromJson(jsonObject[VAR_NAME(indices)], indices);
}

bool Mesh2D::ToFile(const char *path) const {
    Json::Value jsonObject = ToJson();
    return JsonUtility::ToFile(path, jsonObject);
}
bool Mesh2D::FromFile(const char *path) {
    Json::Value jsonObject = JsonUtility::FromFile(path);
    if (jsonObject.isNull())
        return false;
    FromJson(jsonObject);
    return true;
}

Mesh2D Mesh2D::Circle(const vec2 &center, float radius, uint16_t slices) {
    const TriangleIndexType vertexCount = slices;
    const float sliceStepRadians = (2.0f * (float)M_PI / slices);
    float currSliceRadians = 0.0f;
    std::vector<vec2> positions;
    positions.reserve(vertexCount);
    vec2 point;
    for (uint16_t x = 0; x < slices; ++x) {
        // calculate xz
        point.x = radius * cos(currSliceRadians);
        point.y = radius * sin(currSliceRadians);
        // create the vertex position
        // add vertex position
        positions.push_back(center + point);
        currSliceRadians += sliceStepRadians;
    }
    // triangulating
    const TriangleIndexType triangleCount = (vertexCount - 2) * 3;
    std::vector<TriangleIndexType> indices;
    indices.reserve(triangleCount);
    for (uint16_t i = 1; i < slices - 1; ++i) {
        indices.push_back(0);
        indices.push_back(i);
        indices.push_back(i + 1);
    }
#if DEBUG_MODE
    // check indices are good
    for (size_t i = 0; i < indices.size(); ++i)
        assert((size_t)indices[i] < positions.size());
#endif
    return Mesh2D{positions, {}, {}, {}, {}, indices};
}
Mesh2D Mesh2D::Quad(const vec2 &center, float width, float height) {
    const float halfWidth = width * 0.5f;
    const float halfHeight = height * 0.5f;
    constexpr int SIZE = 4;
    vec2 positions[SIZE];
    positions[0] = center + vec2{halfWidth, halfHeight};   // top right
    positions[1] = center + vec2{halfWidth, -halfHeight};  // bot right
    positions[2] = center + vec2{-halfWidth, -halfHeight}; // bot left
    positions[3] = center + vec2{-halfWidth, halfHeight};  // top left
    vec2 uvs[SIZE];
    uvs[0] = {1, 1};
    uvs[1] = {0, 1};
    uvs[2] = {0, 0};
    uvs[3] = {1, 0};
    constexpr int INDEX_COUNT = 6;
    TriangleIndexType indices[INDEX_COUNT] = {3, 2, 0, 0, 2, 1};
    return Mesh2D{{positions, positions + SIZE}, {uvs, uvs + SIZE}, {}, {}, {}, {indices, indices + INDEX_COUNT}};
}
} // namespace Engine