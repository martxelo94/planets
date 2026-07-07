#include "mesh_3d.hpp"
#include "engine/defines.hpp"
#include "engine/graphics/types.hpp"

namespace Engine {

bool Mesh3D::Validate() const {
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

Json::Value Mesh3D::ToJson() const {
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
void Mesh3D::FromJson(const Json::Value &jsonObject) {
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

bool Mesh3D::ToFile(const char *path) const {
    Json::Value jsonObject = ToJson();
    return JsonUtility::ToFile(path, jsonObject);
}
bool Mesh3D::FromFile(const char *path) {
    Json::Value jsonObject = JsonUtility::FromFile(path);
    if (jsonObject.isNull())
        return false;
    FromJson(jsonObject);
    return true;
}

Mesh3D Mesh3D::Sphere(const vec3 &center, float radius, uint16_t rings, uint16_t slices) {
    const TriangleIndexType vertexCount = rings * slices + 2;
    const float ringStepRadians = (float)M_PI / rings; // half circle only
    const float sliceStepRadians = (2.0f * (float)M_PI / slices);
    float currRingRadians = ringStepRadians, currSliceRadians = 0.0f;
    std::vector<vec3> positions;
    positions.reserve(vertexCount);
    vec3 point;
    for (uint16_t y = 0; y < rings; ++y) {
        // calculate height
        point.y = cos(currRingRadians) * radius;
        // calculate radius
        const float hRadius = sin(currRingRadians) * radius;
        for (uint16_t x = 0; x < slices; ++x) {
            // calculate xz
            point.x = hRadius * cos(currSliceRadians);
            point.z = hRadius * sin(currSliceRadians);
            // create the vertex position
            // add vertex position
            positions.push_back(center + point);
            currSliceRadians += sliceStepRadians;
        }

        currSliceRadians = 0.0f;
        currRingRadians += ringStepRadians;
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
    for (uint16_t y = 0; y < rings - 1; ++y) {
        const uint16_t currentRingIdx = y * slices;
        for (uint16_t x = 0; x < slices - 1; ++x) {
            const uint16_t curr = currentRingIdx + x;
            // quad
            indices.push_back(curr);
            indices.push_back(curr + 1);
            indices.push_back(curr + slices + 1);

            indices.push_back(curr + 1);
            indices.push_back(curr + slices + 1);
            indices.push_back(curr + slices);
        }
        // last quad
        indices.push_back(currentRingIdx + slices - 1);
        indices.push_back(currentRingIdx);
        indices.push_back(currentRingIdx + slices);

        indices.push_back(currentRingIdx + slices - 1);
        indices.push_back(currentRingIdx + slices);
        indices.push_back(currentRingIdx + 2 * slices - 1);
    }
    const TriangleIndexType topIdx = positions.size() - 2;
    const TriangleIndexType botIdx = positions.size() - 1;
    // poles
    for (uint16_t s = 1; s < slices; ++s) {
        // top
        indices.push_back(s - 1);
        indices.push_back(topIdx);
        indices.push_back(s);
        // bot
        indices.push_back((rings - 1) * slices + s - 1);
        indices.push_back(botIdx);
        indices.push_back((rings - 1) * slices + s);
    }
    // top
    indices.push_back(0);
    indices.push_back(topIdx);
    indices.push_back(0 + 1);
    // bot
    indices.push_back((rings - 1) * slices + 0);
    indices.push_back(botIdx);
    indices.push_back((rings - 1) * slices + 0 + 1);
#if DEBUG_MODE
    // check indices are good
    for (size_t i = 0; i < indices.size(); ++i)
        assert((size_t)indices[i] < positions.size());
#endif
    return Mesh3D{positions, {}, {}, {}, {}, {}, {}, {}, indices};
}
Mesh3D Mesh3D::Quad(const vec3 &center, float width, float height) {
    const float halfWidth = width * 0.5f;
    const float halfHeight = height * 0.5f;
    vec3 positions[4];
    positions[0] = center + vec3{halfWidth, halfHeight, 0};
    positions[1] = center + vec3{halfWidth, -halfHeight, 0};
    positions[2] = center + vec3{-halfWidth, -halfHeight, 0};
    positions[3] = center + vec3{-halfWidth, halfHeight, 0};
    TriangleIndexType indices[6] = {3, 2, 0, 0, 2, 1};
    return Mesh3D{{positions, positions + 4}, {}, {}, {}, {}, {}, {}, {}, {indices, indices + 6}};
}
Mesh3D Mesh3D::Cube(const vec3 &center, const vec3 &size) {
    const vec3 halfSize = size * 0.5f;
    vec3 positions[8];
    // top
    positions[0] = center + vec3(halfSize.x, halfSize.y, halfSize.z);
    positions[1] = center + vec3(halfSize.x, halfSize.y, -halfSize.z);
    positions[2] = center + vec3(-halfSize.x, halfSize.y, halfSize.z);
    positions[3] = center + vec3(-halfSize.x, halfSize.y, -halfSize.z);
    // bot
    positions[4] = center + vec3(halfSize.x, -halfSize.y, halfSize.z);
    positions[5] = center + vec3(halfSize.x, -halfSize.y, -halfSize.z);
    positions[6] = center + vec3(-halfSize.x, -halfSize.y, halfSize.z);
    positions[7] = center + vec3(-halfSize.x, -halfSize.y, -halfSize.z);

    TriangleIndexType indices[36]={
        // top (+Y)
        0, 3,2, 0, 1, 3,
        // front (+Z)
        4,2, 6, 4,0, 2,
        // left (+X)
        5, 0, 4, 5, 1, 0,
        // bot (-Y)
        6, 7, 5, 6, 5, 4,
        // back (-Z)
        7, 1, 5, 7, 3, 1,
        // right (-X)
        6, 3, 7, 6, 2, 3

    };
    return Mesh3D{{positions, positions + 8}, {}, {},{},{},{},{},{}, {indices, indices + 36}};
}

} // namespace Engine