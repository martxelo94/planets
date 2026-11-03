#ifndef MESH_BUFFER_HPP
#define MESH_BUFFER_HPP

#include "graphics/types.hpp"
// #include <GLFW/glfw3.h>

namespace Engine {
struct Mesh2D;
struct Mesh3D;

struct MeshBuffer {
    struct Handle {
        friend struct MeshBuffer;

    private:
        GLuint vao = 0; // vertex array object
        TriangleIndexType indexCount = 0;

    public:
        Handle() = default;
        Handle(GLuint vao, TriangleIndexType indexCount);
        void Bind() const;
        void Draw(GLuint mode = GL_TRIANGLES) const;
        void DrawInstanced(int count, GLuint mode = GL_TRIANGLES) const;
        void DrawArrays(GLuint mode = GL_TRIANGLE_STRIP) const;
        void DrawArraysInstanced(int count, GLuint mode = GL_TRIANGLE_STRIP) const;
    };
    static const GLuint VBO_SIZE = 6; // p n uv c t b
private:
    GLuint vbo[VBO_SIZE] = {0}; // vertex buffer object
    GLuint ibo = 0;             // index buffer object
    Handle handle;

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

    inline const Handle &GetHandle() const { return handle; }
    inline bool IsValid() const { return handle.vao != 0; }

    inline void Bind() const { handle.Bind(); }
    // glDrawElements wrapper
    inline void Draw(GLuint mode = GL_TRIANGLES) const { handle.Draw(mode); }
    // glDrawElementsInstanced wrapper
    inline void DrawInstanced(int count, GLuint mode = GL_TRIANGLES) const { handle.DrawInstanced(count, mode); }
    // glDrawArrays wrapper
    inline void DrawArrays(GLuint mode = GL_TRIANGLE_STRIP) const { handle.DrawArrays(mode); }
    // glDrawArraysInstanced wrapper
    inline void DrawArraysInstanced(int count, GLuint mode = GL_TRIANGLE_STRIP) const { handle.DrawArraysInstanced(count, mode); }

public:
    static void CreateAttributeBuffer(GLuint *vbo, const void *data, int index, int attributeSize, int attributeCount, int vertexCount, GLenum type, GLboolean normalized);
};
} // namespace Engine

#endif