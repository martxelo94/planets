#include "mesh_3d.hpp"
#include "engine/defines.hpp"
#include "engine/graphics/types.hpp"

namespace Engine {

namespace {
void ComputeTangentBasis(std::vector<vec3> &tangents, std::vector<vec3> &bitangents,
                         const std::vector<vec3> &positions, const std::vector<vec3> &normals, const std::vector<vec2> &uvs,
                         const std::vector<TriangleIndexType> indices) {
    for (TriangleIndexType i = 0; i < indices.size(); i += 3) {
        TriangleIndexType i0 = indices[i];
        TriangleIndexType i1 = indices[i + 1];
        TriangleIndexType i2 = indices[i + 2];

        vec3 p0 = positions[i0];
        vec3 p1 = positions[i1];
        vec3 p2 = positions[i2];

        vec3 dPos0 = p1 - p0;
        vec3 dPos1 = p2 - p0;

        vec2 t0 = uvs[i0];
        vec2 t1 = uvs[i1];
        vec2 t2 = uvs[i2];

        vec2 dTex0 = t1 - t0;
        vec2 dTex1 = t2 - t0;

        float det = glm::determinant(mat2(dTex0, dTex1));
        if (glm::epsilonEqual(det, 0.f, FLT_EPSILON)) {
            continue;
        }
        float invDet = 1.f / det;

        vec3 T = invDet * (dTex1.y * dPos0 - dTex0.y * dPos1);
        vec3 B = invDet * (dTex0.x * dPos1 - dTex1.x * dPos0);

        tangents[i0] += T;
        tangents[i1] += T;
        tangents[i2] += T;

        bitangents[i0] += B;
        bitangents[i1] += B;
        bitangents[i2] += B;
    }
    const TriangleIndexType vertexCount = positions.size();
    // Gram-Schmidt
    for (TriangleIndexType i = 0; i < vertexCount; i++) {
        vec3 T = tangents[i];
        vec3 N = normals[i];
        T = T - (glm::dot(T, N) * N);

        vec3 B = bitangents[i];
        B = B - glm::dot(N, B) * N - glm::dot(T, B) * T;

#if SANITY_CHECK_TANGENTS
        // sanity check for 0 length
        float mag = glm::dot(T, T);
        if (glm::epsilonNotEqual(mag, 0.f, FLT_EPSILON))
#endif
            T = glm::normalize(T);
#if SANITY_CHECK_TANGENTS
        mag = glm::dot(B, B);
        if (glm::epsilonNotEqual(mag, 0.f, FLT_EPSILON))
#endif
            B = glm::normalize(B);
        tangents[i] = T;
        bitangents[i] = B;
    }
}
} // namespace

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
    // if (indices.empty())
    //     return false;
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
#pragma region PRIMITIVE MESHES
// Only positions and indices.
// Last slice points do not overlap
Mesh3D Mesh3D::SphereSimple(const vec3 &center, float radius, uint16_t rings, uint16_t slices) {
    const TriangleIndexType vertexCount = rings * slices + 2;
    const float ringStepRadians = (float)M_PI / rings; // half circle only
    const float sliceStepRadians = float(M_PI * 2) / slices;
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
            indices.push_back(curr + slices);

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
    indices.push_back(0 + 1);
    indices.push_back(0);
    indices.push_back(topIdx);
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
// All components.
// Last slice points overlap for correct 2D texture mapping
Mesh3D Mesh3D::Sphere(const vec3 &center, float radius, uint16_t rings, uint16_t slices) {
    const TriangleIndexType vertexCount = rings * slices + 2 + slices;
    const float ringStepRadians = (float)M_PI / rings; // half circle only
    const float sliceStepRadians = float(M_PI * 2) / slices;
    float currRingRadians = ringStepRadians, currSliceRadians = 0.0f;
    std::vector<vec3> positions, normals, tangents, bitangents;
    std::vector<vec2> uvs;
    positions.reserve(vertexCount);
    normals.reserve(vertexCount);
    tangents.resize(vertexCount); // creamos los elementos para modificarlos directamente mas tarde
    bitangents.resize(vertexCount);
    uvs.reserve(vertexCount);
    vec3 point;
    for (uint16_t y = 0; y < rings; ++y) {
        // calculate height
        point.y = cos(currRingRadians);
        // calculate radius
        const float hRadius = sin(currRingRadians);
        for (uint16_t x = 0; x <= slices; ++x) {
            // calculate xz
            point.x = hRadius * cos(currSliceRadians);
            point.z = hRadius * sin(currSliceRadians);
            // create the vertex position
            // add vertex position
            positions.push_back(center + point * radius);
            normals.push_back(point);
            uvs.push_back({currSliceRadians / float(M_PI * 2), currRingRadians / M_PI});
            currSliceRadians += sliceStepRadians;
        }

        currSliceRadians = 0.0f;
        currRingRadians += ringStepRadians;
    }
    // add poles
    positions.push_back(center + vec3{0, radius, 0}); // top
    normals.push_back(vec3{0, 1, 0});
    uvs.push_back({0.5, 0});
    positions.push_back(center + vec3{0, -radius, 0}); // bot
    normals.push_back(vec3{0, -1, 0});
    uvs.push_back({0.5, 1}); // bot
    // time of triangulating
    const TriangleIndexType ringTriangleCount = slices * 2 * 3;
    const TriangleIndexType triangleCount = (ringTriangleCount * (rings - 1)) + (slices * 3 * 2);
    std::vector<TriangleIndexType> indices;
    indices.reserve(triangleCount);
    // middle triangles
    for (uint16_t y = 0; y < rings - 1; ++y) {
        const uint16_t currentRingIdx = y * (slices + 1);
        for (uint16_t x = 0; x < slices; ++x) {
            const uint16_t curr = currentRingIdx + x;
            // quad
            indices.push_back(curr);
            indices.push_back(curr + slices + 1);
            indices.push_back(curr + 1);

            indices.push_back(curr + 1);
            indices.push_back(curr + slices + 1);
            indices.push_back(curr + slices + 2);
        }
    }
    const TriangleIndexType topIdx = positions.size() - 2;
    const TriangleIndexType botIdx = positions.size() - 1;
    // poles
    for (uint16_t s = 0; s < slices; ++s) {
        // top
        indices.push_back(topIdx);
        indices.push_back(s);
        indices.push_back(s + 1);
        // bot
        indices.push_back((rings - 1) * slices + s);
        indices.push_back(botIdx);
        indices.push_back((rings - 1) * slices + s + 1);
    }
    ComputeTangentBasis(tangents, bitangents, positions, normals, uvs, indices);
#if DEBUG_MODE
    // check indices are good
    for (size_t i = 0; i < indices.size(); ++i)
        assert((size_t)indices[i] < positions.size());
#endif
    return Mesh3D{positions, normals, tangents, bitangents, uvs, {}, {}, {}, indices};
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
Mesh3D Mesh3D::Circle(const vec3 &center, float radius, int slices) {
    std::vector<vec3> positions;
    positions.resize(slices);
    const float radianStep = (M_PI * 2) / float(slices);
    float currentRadians = 0.0f;
    for (int i = 0; i < slices; ++i) {
        positions[i] = center + vec3{
                                    cos(currentRadians) * radius,
                                    sin(currentRadians) * radius,
                                    0.0f};
        currentRadians += radianStep;
    }
    return Mesh3D{positions, {}, {}, {}, {}, {}, {}, {}, {}};
}
Mesh3D Mesh3D::Cube(const vec3 &center, const vec3 &size) {
    const vec3 halfSize = size * 0.5f;
    const size_t VERTEX_COUNT = 8;
    vec3 positions[VERTEX_COUNT];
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
    const size_t INDEX_COUNT = 36;
    TriangleIndexType indices[INDEX_COUNT] = {
        // top (+Y)
        0, 3, 2, 0, 1, 3,
        // front (+Z)
        4, 2, 6, 4, 0, 2,
        // left (+X)
        5, 0, 4, 5, 1, 0,
        // bot (-Y)
        6, 7, 5, 6, 5, 4,
        // back (-Z)
        7, 1, 5, 7, 3, 1,
        // right (-X)
        6, 3, 7, 6, 2, 3};
    return Mesh3D{{positions, positions + VERTEX_COUNT}, {}, {}, {}, {}, {}, {}, {}, {indices, indices + INDEX_COUNT}};
}
// 24 vertices, each face 4 vertices
Mesh3D Mesh3D::CubeFlat(const vec3 &center, const vec3 &size) {
    const vec3 halfSize = size * 0.5f;
    const size_t VERTEX_COUNT = 24;
    vec3 positions[VERTEX_COUNT];
    {
        // top (+Y)
        positions[0] = center + vec3(halfSize.x, halfSize.y, halfSize.z);
        positions[1] = center + vec3(halfSize.x, halfSize.y, -halfSize.z);
        positions[2] = center + vec3(-halfSize.x, halfSize.y, halfSize.z);
        positions[3] = center + vec3(-halfSize.x, halfSize.y, -halfSize.z);
        // bot (-Y)
        positions[4] = center + vec3(halfSize.x, -halfSize.y, halfSize.z);
        positions[5] = center + vec3(halfSize.x, -halfSize.y, -halfSize.z);
        positions[6] = center + vec3(-halfSize.x, -halfSize.y, halfSize.z);
        positions[7] = center + vec3(-halfSize.x, -halfSize.y, -halfSize.z);
        // left (+X)
        positions[8] = positions[0];
        positions[9] = positions[1];
        positions[10] = positions[4];
        positions[11] = positions[5];
        // right (-X)
        positions[12] = positions[2];
        positions[13] = positions[3];
        positions[14] = positions[6];
        positions[15] = positions[7];
        // front (+Z)
        positions[16] = positions[2];
        positions[17] = positions[0];
        positions[18] = positions[6];
        positions[19] = positions[4];
        // back (-Z)
        positions[20] = positions[1];
        positions[21] = positions[3];
        positions[22] = positions[5];
        positions[23] = positions[7];
    }
    vec3 normals[VERTEX_COUNT];
    {
        // top (+Y)
        normals[0] = vec3(0, 1, 0);
        normals[1] = vec3(0, 1, 0);
        normals[2] = vec3(0, 1, 0);
        normals[3] = vec3(0, 1, 0);
        // bot (-Y)
        normals[4] = vec3(0, -1, 0);
        normals[5] = vec3(0, -1, 0);
        normals[6] = vec3(0, -1, 0);
        normals[7] = vec3(0, -1, 0);
        // left (+X)
        normals[8] = vec3(1, 0, 0);
        normals[9] = vec3(1, 0, 0);
        normals[10] = vec3(1, 0, 0);
        normals[11] = vec3(1, 0, 0);
        // right (-X)
        normals[12] = vec3(-1, 0, 0);
        normals[13] = vec3(-1, 0, 0);
        normals[14] = vec3(-1, 0, 0);
        normals[15] = vec3(-1, 0, 0);
        // front (+Z)
        normals[16] = vec3(0, 0, 1);
        normals[17] = vec3(0, 0, 1);
        normals[18] = vec3(0, 0, 1);
        normals[19] = vec3(0, 0, 1);
        // back (-Z)
        normals[20] = vec3(0, 0, -1);
        normals[21] = vec3(0, 0, -1);
        normals[22] = vec3(0, 0, -1);
        normals[23] = vec3(0, 0, -1);
    }
    const size_t INDEX_COUNT = 36;
    TriangleIndexType indices[INDEX_COUNT] = {
        // top (+Y)
        0, 2, 1, 1, 2, 3,
        // bot (-Y)
        4, 6, 5, 5, 6, 7,
        // left (+X)
        8, 10, 9, 9, 10, 11,
        // right (-X)
        12, 14, 13, 13, 14, 15,
        // front (+Z)
        16, 18, 17, 17, 18, 19,
        // back (-Z)
        20, 22, 21, 21, 22, 23};
    return Mesh3D{{positions, positions + VERTEX_COUNT}, {normals, normals + VERTEX_COUNT}, {}, {}, {}, {}, {}, {}, {indices, indices + INDEX_COUNT}};
}
#pragma endregion
} // namespace Engine