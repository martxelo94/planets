#include "mesh.hpp"
#include "engine/defines.hpp"
#include "engine/graphics/types.hpp"

namespace Engine {

bool Mesh::Validate() const {
    const size_t vertexCount = positions.size();
    if (vertexCount == 0)
        return false;
    if (!normals.empty() && normals.size() != vertexCount)
        return false;
    if (!tangents.empty() && tangents.size() != vertexCount)
        return false;
    if (!bitangents.empty() && bitangents.size() != vertexCount)
        return false;
    if (!uvs.empty() && uvs.size() != vertexCount)
        return false;
    if (!colors.empty() && colors.size() != vertexCount)
        return false;
    if (!boneWeights.empty() && boneWeights.size() != vertexCount)
        return false;
    if (!boneIndices.empty() && boneIndices.size() != vertexCount)
        return false;
    if (indices.empty())
        return false;
    return true;
}

Json::Value Mesh::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(positions)] = JsonUtility::ToJson(positions);
    jsonObject[VAR_NAME(normals)] = JsonUtility::ToJson(normals);
    jsonObject[VAR_NAME(tangents)] = JsonUtility::ToJson(tangents);
    jsonObject[VAR_NAME(bitangents)] = JsonUtility::ToJson(bitangents);
    jsonObject[VAR_NAME(uvs)] = JsonUtility::ToJson(uvs);
    jsonObject[VAR_NAME(colors)] = JsonUtility::ToJson(colors);
    jsonObject[VAR_NAME(boneWeights)] = JsonUtility::ToJson(boneWeights);
    jsonObject[VAR_NAME(boneIndices)] = JsonUtility::ToJson(boneIndices);
    jsonObject[VAR_NAME(indices)] = JsonUtility::ToJson(indices);
    return jsonObject;
}
void Mesh::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(positions)], positions);
    JsonUtility::FromJson(jsonObject[VAR_NAME(normals)], normals);
    JsonUtility::FromJson(jsonObject[VAR_NAME(tangents)], tangents);
    JsonUtility::FromJson(jsonObject[VAR_NAME(bitangents)], bitangents);
    JsonUtility::FromJson(jsonObject[VAR_NAME(uvs)], uvs);
    JsonUtility::FromJson(jsonObject[VAR_NAME(colors)], colors);
    JsonUtility::FromJson(jsonObject[VAR_NAME(boneWeights)], boneWeights);
    JsonUtility::FromJson(jsonObject[VAR_NAME(boneIndices)], boneIndices);
    JsonUtility::FromJson(jsonObject[VAR_NAME(indices)], indices);
}

bool Mesh::ToFile(const char *path) const {
    Json::Value jsonObject = ToJson();
    return JsonUtility::ToFile(path, jsonObject);
}
bool Mesh::FromFile(const char *path) {
    Json::Value jsonObject = JsonUtility::FromFile(path);
    if (jsonObject.isNull())
        return false;
    FromJson(jsonObject);
    return true;
}

Mesh Mesh::Sphere(const vec3 &center, float radius, uint16_t rings, uint16_t slices) {
    const TriangleIndexType vertexCount = rings * slices + 2;
    const float ringStep = (float)M_PI / rings; // half circle only
    const float sliceStep = (2.0f * (float)M_PI / slices);
    float currRing = ringStep, currSlice = 0.0f;
    std::vector<vec3> positions;
    positions.reserve(vertexCount);
    for (uint16_t r = 0; r < rings; ++r) {
        // calculate height
        const float y = cos(currRing) * radius;
        // calculate radius
        const float hRadius = sin(currRing) * radius;
        for (uint16_t s = 0; s < slices; ++s) {
            // calculate xz
            const float x = hRadius * cos(currSlice);
            const float z = hRadius * sin(currSlice);
            // create the vertex position
            const vec3 pos{x, y, z};
            // add vertex position
            positions.push_back(center + pos);
            currSlice += sliceStep;
        }

        currSlice = 0.0f;
        currRing += ringStep;
    }
    // add poles
    positions.push_back(center + vec3{0, radius, 0});  // top
    positions.push_back(center + vec3{0, -radius, 0}); // bot

    // time of triangulating
    const TriangleIndexType ringTriangleCount = slices * 2 * 3;
    const TriangleIndexType triangleCount = (ringTriangleCount * (rings - 1)) + (slices * 3 * 2);
    std::vector<TriangleIndexType> indices;
    indices.reserve(triangleCount);
    // middle triangles
    for (uint16_t r = 0; r < rings - 1; ++r) {
        for (uint16_t s = 1; s < slices; ++s) {
            const uint16_t curr = (r * (slices + 1)) + s;
            // quad
            indices.push_back(curr);
            indices.push_back(curr + 1);
            indices.push_back(curr + slices + 1);

            indices.push_back(curr + 1);
            indices.push_back(curr + slices + 1 + 1);
            indices.push_back(curr + slices + 1);
        }
        // last quad
        indices.push_back(0);
        indices.push_back(0 + 1);
        indices.push_back(triangleCount - 2);

        indices.push_back(0 + 1);
        indices.push_back(triangleCount - 1);
        indices.push_back(triangleCount - 2);
    }
    // poles
    for (uint16_t s = 1; s < slices; ++s) {
        // top
        indices.push_back(s);
        indices.push_back(vertexCount - 2);
        indices.push_back(s + 1);
        // bot
        indices.push_back((rings - 1) * slices + s);
        indices.push_back(vertexCount - 1);
        indices.push_back((rings - 1) * slices + s + 1);
    }
    // top
    indices.push_back(0);
    indices.push_back(vertexCount - 2);
    indices.push_back(0 + 1);
    // bot
    indices.push_back((rings - 1) * slices + 0);
    indices.push_back(vertexCount - 1);
    indices.push_back((rings - 1) * slices + 0 + 1);
#if DEBUG_MODE
    // check indices are good
    for (size_t i = 0; i < indices.size(); ++i)
        assert((size_t)indices[i] < positions.size());
#endif
    return Mesh{positions, {}, {}, {}, {}, {}, {}, {}, indices};
}
Mesh Mesh::Quad(const vec3 &center, float width, float height) {
    const float halfWidth = width * 0.5f;
    const float halfHeight = height * 0.5f;
    vec3 positions[4];
    positions[0] = center + vec3{halfWidth, halfHeight, 0};
    positions[1] = center + vec3{halfWidth, -halfHeight, 0};
    positions[2] = center + vec3{-halfWidth, -halfHeight, 0};
    positions[3] = center + vec3{-halfWidth, halfHeight, 0};
    TriangleIndexType indices[6] = {3, 2, 0, 0, 2, 1};
    return Mesh{{positions, positions + 4}, {}, {}, {}, {}, {}, {}, {}, {indices, indices + 6}};
}
Mesh Mesh::Cube(const vec3 &center, const vec3 &size) {
  return Mesh{};
}

} // namespace Engine