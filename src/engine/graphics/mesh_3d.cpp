#include "mesh_3d.hpp"
#include "defines.hpp"
#include "graphics/types.hpp"
#include "math/types.hpp"
#include <array>

namespace Engine {

#pragma region UTILITY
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
template <typename T>
void AppendVector(std::vector<T> &dest, const std::vector<T> &other) {
    dest.reserve(dest.size() + other.size());
    dest.insert(dest.end(), other.begin(), other.end());
}
} // namespace
#pragma endregion

#pragma region MESH3D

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

void Mesh3D::Add(const Mesh3D &other) {
    const TriangleIndexType vertexCount = positions.size();
    AppendVector(positions, other.positions);
    AppendVector(normals, other.normals);
    AppendVector(tangents, other.bitangents);
    AppendVector(uvs, other.uvs);
    AppendVector(colors, other.colors);
    AppendVector(boneIndices, other.boneIndices);
    AppendVector(boneWeights, other.boneWeights);
    const TriangleIndexType indexCount = indices.size();
    AppendVector(indices, other.indices);
    for (int i = indexCount; i < indices.size(); ++i)
        indices[i] += vertexCount;
}

#pragma endregion

#pragma region JSON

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
#pragma endregion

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
            indices.push_back(curr + 1);
            indices.push_back(curr + slices + 1);

            indices.push_back(curr + 1);
            indices.push_back(curr + slices + 2);
            indices.push_back(curr + slices + 1);
        }
    }
    const TriangleIndexType topIdx = positions.size() - 2;
    const TriangleIndexType botIdx = positions.size() - 1;
    // poles
    for (uint16_t s = 0; s < slices; ++s) {
        // top
        indices.push_back(topIdx);
        indices.push_back(s + 1);
        indices.push_back(s);
        // bot
        indices.push_back(botIdx);
        indices.push_back((rings - 1) * slices + s);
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
Mesh3D Mesh3D::SphereCubemap(const vec3 &center, float radius, int subdivisions) {
    const vec2 size(2.0f * radius);
    const ivec2 subs(subdivisions);
    // +X
    Mesh3D right = Quad({1, 0, 0}, {1, 0, 0}, size, subs);
    // -X
    Mesh3D left = Quad({-1, 0, 0}, {-1, 0, 0}, size, subs);
    // +Y
    Mesh3D top = Quad({0, 1, 0}, {0, 1, 0}, size, subs);
    // -Y
    Mesh3D bottom = Quad({0, -1, 0}, {0, -1, 0}, size, subs);
    // +Z
    Mesh3D back = Quad({0, 0, 1}, {0, 0, 1}, size, subs);
    // -Z
    Mesh3D front = Quad({0, 0, -1}, {0, 0, -1}, size, subs);
    // final mesh
    Mesh3D mesh;
    mesh.Add(right);
    mesh.Add(left);
    mesh.Add(top);
    mesh.Add(bottom);
    mesh.Add(back);
    mesh.Add(front);

    // normalize sphere
    for (int i = 0; i < mesh.positions.size(); ++i) {
        vec3 normal = glm::normalize(mesh.positions[i]);
        mesh.normals[i] = normal;
        mesh.positions[i] = normal * radius;
    }
    mesh.tangents.resize(mesh.positions.size());
    mesh.bitangents.resize(mesh.positions.size());
    ComputeTangentBasis(mesh.tangents, mesh.bitangents, mesh.positions, mesh.normals, mesh.uvs, mesh.indices);
    return mesh;
}
Mesh3D Mesh3D::Quad(const vec3 &center, const vec3 &normal, const vec2 &size, const ivec2 &subdivisions) {
    const float halfWidth = size.x * 0.5f;
    const float halfHeight = size.y * 0.5f;
    const int rowSize = subdivisions.x + 1;
    const TriangleIndexType vertexCount = rowSize * (subdivisions.y + 1);
    Mesh3D mesh;
    mesh.positions.resize(vertexCount);
    mesh.normals.resize(vertexCount, normal);
    mesh.uvs.resize(vertexCount);

    const vec3 defaultDirection = {0, 0, 1};
    quat rotation = glm::rotation(defaultDirection, normal);
    mat4 transform = glm::translate(center) * mat4(rotation);
    for (int y = 0; y <= subdivisions.y; ++y) {
        float u = float(y) / subdivisions.y;
        float yPos = glm::mix(-halfHeight, halfHeight, u);
        int rowIdx = y * rowSize;
        for (int x = 0; x <= subdivisions.x; ++x) {
            float t = float(x) / subdivisions.x;
            float xPos = glm::mix(-halfWidth, halfWidth, t);
            int idx = rowIdx + x;
            vec4 pos{xPos, yPos, 0, 1};
            mesh.positions[idx] = transform * pos;
            mesh.uvs[idx] = {t, u};
        }
    }
    mesh.indices.reserve(subdivisions.x * subdivisions.y * 6);
    for (int y = 0; y < subdivisions.y; ++y) {
        int rowIdx = y * rowSize;
        for (int x = 0; x < subdivisions.x; ++x) {
            int idx = rowIdx + x;
            mesh.indices.push_back(idx);
            mesh.indices.push_back(idx + 1);
            mesh.indices.push_back(idx + rowSize);

            mesh.indices.push_back(idx + 1);
            mesh.indices.push_back(idx + rowSize + 1);
            mesh.indices.push_back(idx + rowSize);
        }
    }
    return mesh;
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
    // +X
    Mesh3D right = Quad({halfSize.x, 0, 0}, {1, 0, 0}, {size.z, size.y});
    // -X
    Mesh3D left = Quad({-halfSize.x, 0, 0}, {-1, 0, 0}, {size.z, size.y});
    // +Y
    Mesh3D top = Quad({0, halfSize.y, 0}, {0, 1, 0}, {size.x, size.z});
    // -Y
    Mesh3D bottom = Quad({0, -halfSize.y, 0}, {0, -1, 0}, {size.x, size.z});
    // +Z
    Mesh3D back = Quad({0, 0, halfSize.z}, {0, 0, 1}, {size.x, size.y});
    // -Z
    Mesh3D front = Quad({0, 0, -halfSize.z}, {0, 0, -1}, {size.x, size.y});
    // final mesh
    Mesh3D mesh;
    mesh.Add(right);
    mesh.Add(left);
    mesh.Add(top);
    mesh.Add(bottom);
    mesh.Add(back);
    mesh.Add(front);

    return mesh;
}
Mesh3D Mesh3D::CubeMap(const vec3 &center, float size, const ivec2 &subdivisions) {
    const int FACE_COUNT = 6;
    const vec3 cubemapFaceDir[FACE_COUNT] = {{1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}};
    const vec3 cubemapVerticalDir[FACE_COUNT] = {{0, -1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}, {0, -1, 0}, {0, -1, 0}};
    const vec3 cubemapHorizontalDir[FACE_COUNT] = {{0, 0, -1}, {0, 0, 1}, {1, 0, 0}, {1, 0, 0}, {1, 0, 0}, {-1, 0, 0}};
    const int rowSize = subdivisions.x + 1;
    const TriangleIndexType faceVertexCount = rowSize * (subdivisions.y + 1);
    const TriangleIndexType vertexCount = faceVertexCount * FACE_COUNT;
    Mesh3D mesh;
    mesh.positions.resize(vertexCount);
    mesh.normals.resize(vertexCount);
    mesh.tangents.resize(vertexCount);
    mesh.bitangents.resize(vertexCount);
    mesh.uvs.resize(vertexCount);
    mesh.indices.reserve(subdivisions.x * subdivisions.y * 6 * FACE_COUNT);
    const float halfSize = size * 0.5f;

    for (int i = 0; i < FACE_COUNT; ++i) {
        const vec3 h = cubemapHorizontalDir[i];
        const vec3 hh = h * halfSize;
        const vec3 v = cubemapVerticalDir[i];
        const vec3 hv = v * halfSize;
        const vec3 d = cubemapFaceDir[i];
        const vec3 hd = d * halfSize;
        const TriangleIndexType faceIdx = i * faceVertexCount;
        for (int y = 0; y <= subdivisions.y; ++y) {
            const float uvY = float(y) / subdivisions.y;
            const vec3 yPos = glm::mix(-hv, hv, uvY);
            const TriangleIndexType rowIdx = faceIdx + y * rowSize;
            for (int x = 0; x <= subdivisions.x; ++x) {
                const float uvX = float(x) / subdivisions.x;
                const vec3 xPos = glm::mix(-hh, hh, uvX);
                const TriangleIndexType idx = rowIdx + x;
                mesh.positions[idx] = hd + yPos + xPos;
                mesh.normals[idx] = d;
                mesh.uvs[idx] = {uvX, uvY};
            }
        }
        for (int y = 0; y < subdivisions.y; ++y) {
            const TriangleIndexType rowIdx = faceIdx + y * rowSize;
            for (int x = 0; x < subdivisions.x; ++x) {
                const TriangleIndexType idx = rowIdx + x;
                mesh.indices.push_back(idx);
                mesh.indices.push_back(idx + 1);
                mesh.indices.push_back(idx + rowSize);

                mesh.indices.push_back(idx + 1);
                mesh.indices.push_back(idx + rowSize + 1);
                mesh.indices.push_back(idx + rowSize);
            }
        }
    }
    ComputeTangentBasis(mesh.tangents, mesh.bitangents, mesh.positions, mesh.normals, mesh.uvs, mesh.indices);
    return mesh;
}
#pragma endregion
} // namespace Engine