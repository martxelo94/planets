#include <glad/gl.h>
#include "primitive.hpp"
#include "engine/math/plane.hpp"
#include "mesh.hpp"
#include "shader_program.hpp"
#include "types.hpp"

#define LOC_MVP   0
#define LOC_COLOR 1

namespace Engine {

Primitive primitive;

void Primitive::Init() {}
void Primitive::Free() {}

void Primitive::SetViewProjection(const mat4 &vp) { _vp = vp; }
void Primitive::SetShaderProgram(const ShaderProgram &sh) {
    _sh = &sh;
    _shaderLocs[LOC_MVP] = sh.GetUniformLocation(UNIFORM_MVP);
    _shaderLocs[LOC_COLOR] = sh.GetUniformLocation(UNIFORM_COLOR);
}

void Primitive::DrawPoint(const vec3 &point, Color32 color) {
    // TODO: implement me
}

void Primitive::DrawPoints(const std::vector<vec3> &points, Color32 color) {
    // TODO: implement me
}

void Primitive::DrawQuad(const vec3 &pos, const vec3 &scale,
                         const vec3 &faceDirection, Color32 color) {
    mat4 mvp = _vp * glm::translate(pos) * glm::scale(scale) *
               glm::lookAt(faceDirection, {}, {0, 1, 0});
    _sh->Use();
    glUniformMatrix4fv(_shaderLocs[LOC_MVP], 1, GL_FALSE, &(mvp[0][0]));
    color.SetUniformRGBA(_shaderLocs[LOC_COLOR]);
    _quad.Bind();
    _quad.Draw();
}

void Primitive::DrawCube(const vec3 &pos, const vec3 &scale,
                         const vec3 &rotationRadianAngles, Color32 color) {
    mat4 mvp = _vp * glm::translate(pos) * glm::scale(scale) *
               mat4(quat(rotationRadianAngles));
    _sh->Use();
    glUniformMatrix4fv(_shaderLocs[LOC_MVP], 1, GL_FALSE, &(mvp[0][0]));
    color.SetUniformRGBA(_shaderLocs[LOC_COLOR]);
    _cube.Bind();
    _cube.Draw();
}

void Primitive::DrawSphere(const vec3 &pos, float radius, Color32 color) {
    mat4 mvp = _vp * glm::translate(pos) * glm::scale(vec3{radius});
    _sh->Use();
    glUniformMatrix4fv(_shaderLocs[LOC_MVP], 1, GL_FALSE, &(mvp[0][0]));
    color.SetUniformRGBA(_shaderLocs[LOC_COLOR]);
    _sphere.Bind();
    _sphere.Draw();
}

void Primitive::DrawLine(const std::vector<vec3> &linePoints, Color32 color) {
    if (linePoints.empty())
        return;

    GLuint vao, vbo;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vec3) * linePoints.size(),
                 linePoints.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);

    _sh->Use();
    glUniformMatrix4fv(_shaderLocs[LOC_MVP], 1, GL_FALSE, &(_vp[0][0]));
    color.SetUniformRGBA(_shaderLocs[LOC_COLOR]);
    glDrawArrays(GL_LINES, 0, (GLsizei)linePoints.size());

    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
}
void Primitive::DrawLine(const std::vector<vec2> &linePoints, Color32 color) {
    if (linePoints.empty())
        return;

    GLuint vao, vbo;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vec2) * linePoints.size(),
                 linePoints.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, 0);

    _sh->Use();
    glUniformMatrix4fv(_shaderLocs[LOC_MVP], 1, GL_FALSE, &(_vp[0][0]));
    color.SetUniformRGBA(_shaderLocs[LOC_COLOR]);
    glDrawArrays(GL_LINES, 0, (GLsizei)linePoints.size());

    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
}
void Primitive::DrawGrid(const ivec2 &cells, float separation,
                         Math::Plane plane, Color32 color) {
    // TODO: implement me
}
void Primitive::DrawCircle(const vec2 &pos, float radius, Color32 color) {
    // TODO: implement me
}
} // namespace Engine