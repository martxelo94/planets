#ifndef MESH_BUFFER_HPP
#define MESH_BUFFER_HPP

#include "graphics/types.hpp"
// #include <GLFW/glfw3.h>

namespace Engine {
struct Mesh2D;
struct Mesh3D;

struct MeshBuffer {
    static const GLuint VBO_SIZE = 6; // p n uv c t b
private:
    GLuint vao = 0;             // vertex array object
    GLuint vbo[VBO_SIZE] = {0}; // vertex buffer object
    GLuint ibo = 0;             // index buffer object
    TriangleIndexType indexCount = 0;

public:
    // MeshBuffer() = default;
    // MeshBuffer(const MeshBuffer &) = delete;
    // MeshBuffer(const MeshBuffer &) = default;
    // ~MeshBuffer();
    // MeshBuffer(MeshBuffer &&rhs);
    // MeshBuffer &operator=(MeshBuffer &&rhs);

    void Init(const Mesh2D &mesh);
    void Init(const Mesh3D &mesh);
    void Free();
    inline bool IsValid() const { return vao != 0;}

    void Bind() const;
    // glDrawElements wrapper
    void Draw(GLuint mode = GL_TRIANGLES) const;
    // glDrawElementsInstanced wrapper
    void DrawInstanced(int count, GLuint mode = GL_TRIANGLES) const;
    // glDrawArrays wrapper
    void DrawArrays(GLuint mode = GL_TRIANGLE_STRIP) const;
    // glDrawArraysInstanced wrapper
    void DrawArraysInstanced(int count, GLuint mode = GL_TRIANGLE_STRIP) const;

private:
    void CreateAttributeBuffer(void *data, int index, int attributeSize, int attributeCount, int vertexCount, GLenum type, GLboolean normalized);
};
} // namespace Engine

#endif