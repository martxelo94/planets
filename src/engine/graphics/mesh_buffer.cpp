// #include <glad/gl.h>
#include "mesh_buffer.hpp"
#include "core/debug.hpp"
#include "mesh_2d.hpp"
#include "mesh_3d.hpp"
#include <cassert>
#include <cstring>

namespace Engine {

#pragma region MeshBuffer::Handle
MeshBuffer::Handle::Handle(GLuint vao, TriangleIndexType indexCount)
    : vao(vao)
    , indexCount(indexCount) {}
void MeshBuffer::Handle::Bind() const { glBindVertexArray(vao); }

void MeshBuffer::Handle::Draw(GLuint mode) const {
    glDrawElements(mode, indexCount, MESH_IDX_TYPE, 0);
}
void MeshBuffer::Handle::DrawInstanced(int count, GLuint mode) const {
    glDrawElementsInstanced(mode, indexCount, MESH_IDX_TYPE, 0, count);
}
void MeshBuffer::Handle::DrawArrays(GLuint mode) const {
    glDrawArrays(mode, 0, indexCount);
}
void MeshBuffer::Handle::DrawArraysInstanced(int count, GLuint mode) const {
    glDrawArraysInstanced(mode, 0, indexCount, count);
}
#pragma endregion
// MeshBuffer::~MeshBuffer() {
//     assert(vao == 0);
// }
// MeshBuffer::MeshBuffer(MeshBuffer &&rhs)
//     : vao(std::exchange(rhs.vao, 0))
//     , ibo(std::exchange(rhs.ibo, 0))
//     , indexCount(std::exchange(rhs.indexCount, 0)) {
//     // pass data
//     std::memcpy(vbo, rhs.vbo, sizeof(GLuint) * VBO_SIZE);
//     // erase data
//     std::memset(rhs.vbo, 0, sizeof(GLuint) * VBO_SIZE);
// }
// MeshBuffer &MeshBuffer::operator=(MeshBuffer &&rhs) {
//     assert(vao == 0);
//     // pass data
//     vao = std::exchange(rhs.vao, 0);
//     std::memcpy(vbo, rhs.vbo, sizeof(GLuint) * VBO_SIZE);
//     ibo = std::exchange(rhs.ibo, 0);
//     indexCount = std::exchange(rhs.indexCount, 0);
//     // erase data
//     std::memset(rhs.vbo, 0, sizeof(GLuint) * VBO_SIZE);
//     return *this;
// }
#pragma region Init
void MeshBuffer::Init(const Mesh2D &mesh) {
    assert(handle.vao == 0);

    glGenVertexArrays(1, &handle.vao);
    glBindVertexArray(handle.vao);

    // load positions buffer
    if (!mesh.positions.empty())
        CreateAttributeBuffer(vbo + 0, (void *)mesh.positions.data(), 0, sizeof(vec2), 2,
                              mesh.positions.size(), GL_FLOAT, GL_FALSE);

    // load uvs buffer
    if (!mesh.uvs.empty())
        CreateAttributeBuffer(vbo + 1, (void *)mesh.uvs.data(), 1, sizeof(vec2), 2,
                              mesh.uvs.size(), GL_FLOAT, GL_FALSE);

    // load color buffer
    if (!mesh.colors.empty())
        CreateAttributeBuffer(vbo + 2, (void *)mesh.colors.data(), 2, sizeof(Color32), 4,
                              mesh.colors.size(), GL_UNSIGNED_BYTE, GL_TRUE);

    // TODO: load boneWeights

    // TODO: load boneIndices

    // load index buffer
    if (!mesh.indices.empty()) {
        glGenBuffers(1, &ibo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                     sizeof(TriangleIndexType) * mesh.indices.size(),
                     mesh.indices.data(), GL_STATIC_DRAW);
        handle.indexCount = mesh.indices.size();
    } else {
        // draw with glDrawArrays
        assert(!mesh.positions.empty());
        handle.indexCount = mesh.positions.size();
    }
    // Unbind buffers
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}
void MeshBuffer::Init(const Mesh3D &mesh) {
    assert(handle.vao == 0);

    glGenVertexArrays(1, &handle.vao);
    glBindVertexArray(handle.vao);

    // load positions buffer
    if (!mesh.positions.empty())
        CreateAttributeBuffer(vbo + 0, (void *)mesh.positions.data(), 0, sizeof(vec3), 3,
                              mesh.positions.size(), GL_FLOAT, GL_FALSE);

    // load normals buffer
    if (!mesh.normals.empty())
        CreateAttributeBuffer(vbo + 1, (void *)mesh.normals.data(), 1, sizeof(vec3), 3,
                              mesh.normals.size(), GL_FLOAT, GL_TRUE);
    // load uvs buffer
    if (!mesh.uvs.empty())
        CreateAttributeBuffer(vbo + 2, (void *)mesh.uvs.data(), 2, sizeof(vec2), 2,
                              mesh.uvs.size(), GL_FLOAT, GL_FALSE);

    // load color buffer
    if (!mesh.colors.empty())
        CreateAttributeBuffer(vbo + 3, (void *)mesh.colors.data(), 3, sizeof(Color32), 4,
                              mesh.colors.size(), GL_UNSIGNED_BYTE, GL_TRUE);

    // load tangents
    if (!mesh.tangents.empty())
        CreateAttributeBuffer(vbo + 4, (void *)mesh.tangents.data(), 4, sizeof(vec3), 3,
                              mesh.tangents.size(), GL_FLOAT, GL_FALSE);

    // load bitangent
    if (!mesh.bitangents.empty())
        CreateAttributeBuffer(vbo + 5,(void *)mesh.bitangents.data(), 5, sizeof(vec3), 3,
                              mesh.bitangents.size(), GL_FLOAT, GL_FALSE);

    // TODO: load boneWeights

    // TODO: load boneIndices

    // load index buffer
    if (!mesh.indices.empty()) {
        glGenBuffers(1, &ibo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                     sizeof(TriangleIndexType) * mesh.indices.size(),
                     mesh.indices.data(), GL_STATIC_DRAW);
        handle.indexCount = mesh.indices.size();
    } else {
        // draw with glDrawArrays
        assert(!mesh.positions.empty());
        handle.indexCount = mesh.positions.size();
    }
    // Unbind buffers
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}

#pragma endregion

#pragma region Free

void MeshBuffer::Free() {
    assert(handle.vao != 0);

    glDeleteVertexArrays(1, &handle.vao);
    glDeleteBuffers(VBO_SIZE, vbo);
    glDeleteBuffers(1, &ibo);

    // erase data
    handle.indexCount = 0;
    handle.vao = 0;
    std::memset(vbo, 0, sizeof(GLuint) * VBO_SIZE);
    ibo = 0;

    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}
#pragma endregion

#pragma region Utility
void MeshBuffer::CreateAttributeBuffer(GLuint *vbo, void *data, int index, int attributeSize, int attributeCount, int vertexCount, GLenum type, GLboolean normalized) {
    glGenBuffers(1, vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo[index]);
    glBufferData(GL_ARRAY_BUFFER, attributeSize * vertexCount, data,
                 GL_STATIC_DRAW);
    glEnableVertexAttribArray(index);
    glVertexAttribPointer(index, attributeCount, type, normalized, 0, 0);
    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}
#pragma endregion
} // namespace Engine