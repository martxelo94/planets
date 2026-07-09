#include <glad/gl.h>
#include "primitive.hpp"
#include "engine/defines.hpp"
#include "engine/math/plane.hpp"
#include "engine/math/types.hpp"
#include "mesh_2d.hpp"
#include "mesh_3d.hpp"
#include "shader.hpp"
#include "types.hpp"
#include "utility.hpp"
#include "camera_3d.hpp"
#include "engine/core/window.hpp"
#include "engine/core/debug.hpp"

#define MAX_POINT_BUFFER_SIZE 1024

namespace Engine {

Primitive primitive;

void Primitive::Init() {
    Shader shaders[2];
    shaders[0].Compile(ResourcesPath("shaders/glsl330/primitive_2d.vs").c_str(), GL_VERTEX_SHADER);
    shaders[1].Compile(ResourcesPath("shaders/glsl330/primitive.fs").c_str(), GL_FRAGMENT_SHADER);
    _shader2D.program.Compile(shaders, 2);
    shaders[0].Free();
    shaders[0].Compile(ResourcesPath("shaders/glsl330/primitive_3d.vs").c_str(), GL_VERTEX_SHADER);
    _shader3D.program.Compile(shaders, 2);
    shaders[0].Free();
    shaders[1].Free();

    _shader2D.colorLoc = _shader2D.program.GetUniformLocation(UNIFORM_COLOR);
    _shader2D.transformLoc = _shader3D.program.GetUniformLocation(UNIFORM_TRANSFORM);
    _shader3D.colorLoc = _shader3D.program.GetUniformLocation(UNIFORM_COLOR);
    _shader3D.transformLoc = _shader3D.program.GetUniformLocation(UNIFORM_TRANSFORM);

    shaders[0].Compile(ResourcesPath("shaders/glsl330/infinite_grid.vs").c_str(), GL_VERTEX_SHADER);
    shaders[1].Compile(ResourcesPath("shaders/glsl330/infinite_grid.fs").c_str(), GL_FRAGMENT_SHADER);
    _gridShader.program.Compile(shaders, 2);
    shaders[0].Free();
    shaders[1].Free();

    _gridShader.vpLoc = _gridShader.program.GetUniformLocation("vp");
    _gridShader.cameraPosLoc = _gridShader.program.GetUniformLocation("cameraPos");
    glGenVertexArrays(1, &_gridShader.vao);

    {
        glGenVertexArrays(1, &_shader2D.vao);
        glBindVertexArray(_shader2D.vao);
        glGenBuffers(1, &_shader2D.vbo);
        glBindBuffer(GL_ARRAY_BUFFER, _shader2D.vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vec2) * MAX_POINT_BUFFER_SIZE, NULL,
                     GL_DYNAMIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, 0);

        glGenVertexArrays(1, &_shader3D.vao);
        glBindVertexArray(_shader3D.vao);
        glGenBuffers(1, &_shader3D.vbo);
        glBindBuffer(GL_ARRAY_BUFFER, _shader3D.vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vec3) * MAX_POINT_BUFFER_SIZE, NULL,
                     GL_DYNAMIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
    }

    _quad3D = Mesh3D::Quad({}, 1.0f, 1.0f);
    _quad2D = Mesh2D::Quad({}, 1, 1);
    _cube = Mesh3D::Cube({}, {1, 1, 1});
    _sphere = Mesh3D::Sphere({}, 1.0f, 16, 20);
    _circle = Mesh2D::Circle({}, 1, 32);
    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}
void Primitive::Free() {
    _shader2D.program.Free();
    _shader3D.program.Free();
    _gridShader.program.Free();

    glDeleteVertexArrays(1, &_shader2D.vao);
    glDeleteBuffers(1, &_shader2D.vbo);
    glDeleteVertexArrays(1, &_shader3D.vao);
    glDeleteBuffers(1, &_shader3D.vbo);
    glDeleteVertexArrays(1, &_gridShader.vao);
    _quad3D.Free();
    _quad2D.Free();
    _cube.Free();
    _sphere.Free();
    _circle.Free();
}

// void Primitive::SetViewProjection(const mat4 &vp) { _vp = vp; }
// void Primitive::SetShaderProgram(const ShaderProgram &sh) {
//     _sh = &sh;
//     _shaderLocs[LOC_MVP] = sh.GetUniformLocation(UNIFORM_MVP);
//     _shaderLocs[LOC_COLOR] = sh.GetUniformLocation(UNIFORM_COLOR);
// }

#pragma region WORLD SPACE DRAW
void Primitive::DrawPoint(const vec3 &point, Color32 color) {
    glEnable(GL_PROGRAM_POINT_SIZE);
    _shader3D.program.Use();
    SetUniform(_shader3D.transformLoc, _vp);
    color.SetUniformRGBA(_shader3D.colorLoc);
    glBindVertexArray(_shader3D.vao);
    glBindBuffer(GL_ARRAY_BUFFER, _shader3D.vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, 1 * sizeof(vec3), (void *)(&point));
    glDrawArrays(GL_POINTS, 0, 1);
}

void Primitive::DrawPoints(const std::vector<vec3> &points, Color32 color) {
    if (points.empty())
        return;
    glEnable(GL_PROGRAM_POINT_SIZE);
    _shader3D.program.Use();
    SetUniform(_shader3D.transformLoc, _vp);
    color.SetUniformRGBA(_shader3D.colorLoc);
    glBindVertexArray(_shader3D.vao);
    glBindBuffer(GL_ARRAY_BUFFER, _shader3D.vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, points.size() * sizeof(vec3), points.data());
    glDrawArrays(GL_POINTS, 0, points.size());
}
void Primitive::DrawLine(const std::vector<vec3> &linePoints, Color32 color) {
    if (linePoints.empty())
        return;
    _shader3D.program.Use();
    SetUniform(_shader3D.transformLoc, _vp);
    color.SetUniformRGBA(_shader3D.colorLoc);
    glBindVertexArray(_shader3D.vao);
    glBindBuffer(GL_ARRAY_BUFFER, _shader3D.vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, linePoints.size() * sizeof(vec3), linePoints.data());
    glDrawArrays(GL_LINES, 0, linePoints.size());
}
void Primitive::DrawQuad(const vec3 &pos, const vec3 &scale,
                         const vec3 &faceDirection, Color32 color) {
    mat4 mvp = _vp * glm::translate(pos) * glm::scale(scale) *
               glm::lookAt(faceDirection, {}, {0, 1, 0});
    _shader3D.program.Use();
    SetUniform(_shader3D.transformLoc, mvp);
    color.SetUniformRGBA(_shader3D.colorLoc);
    _quad3D.Bind();
    _quad3D.Draw();
}

void Primitive::DrawCube(const vec3 &pos, const vec3 &scale,
                         const vec3 &rotationRadianAngles, Color32 color) {
    mat4 mvp = _vp * glm::translate(pos) * glm::scale(scale) *
               mat4(quat(rotationRadianAngles));
    _shader3D.program.Use();
    SetUniform(_shader3D.transformLoc, mvp);
    color.SetUniformRGBA(_shader3D.colorLoc);
    _cube.Bind();
    _cube.Draw();
}

void Primitive::DrawSphere(const vec3 &pos, float radius, Color32 color) {
    mat4 mvp = _vp * glm::translate(pos) * glm::scale(vec3{radius});
    _shader3D.program.Use();
    SetUniform(_shader3D.transformLoc, mvp);
    color.SetUniformRGBA(_shader3D.colorLoc);
    _sphere.Bind();
    _sphere.Draw();
}

void Primitive::DrawGrid(const Camera3D &camera, const vec2 &cellSize, Color32 color, Math::Plane plane) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    _gridShader.program.Use();
    mat4 vp = camera.PerspectiveProjection() * camera.View();
    SetUniform(_gridShader.vpLoc, vp);
    SetUniform(_gridShader.cameraPosLoc, camera.position);
    glBindVertexArray(_gridShader.vao);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}
#pragma endregion

#pragma region SCREEN SPACE DRAW
void Primitive::DrawPoint(const vec2 &point, Color32 color) {
    glEnable(GL_PROGRAM_POINT_SIZE);
    _shader2D.program.Use();
    SetUniform(_shader2D.transformLoc, window.Projection());
    color.SetUniformRGBA(_shader2D.colorLoc);
    glBindVertexArray(_shader2D.vao);
    glBindBuffer(GL_ARRAY_BUFFER, _shader2D.vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, 1 * sizeof(vec2), (void *)(&point));
    glDrawArrays(GL_POINTS, 0, 1);
}
void Primitive::DrawPoints(const std::vector<vec2> &points, Color32 color) {
    if (points.empty())
        return;
    glEnable(GL_PROGRAM_POINT_SIZE);
    _shader2D.program.Use();
    SetUniform(_shader2D.transformLoc, window.Projection());
    color.SetUniformRGBA(_shader2D.colorLoc);
    glBindVertexArray(_shader2D.vao);
    glBindBuffer(GL_ARRAY_BUFFER, _shader2D.vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, points.size() * sizeof(vec2), points.data());
    glDrawArrays(GL_POINTS, 0, points.size());
}

void Primitive::DrawLine(const std::vector<vec2> &linePoints, Color32 color) {
    if (linePoints.empty())
        return;

    _shader2D.program.Use();
    SetUniform(_shader2D.transformLoc, window.Projection());
    color.SetUniformRGBA(_shader2D.colorLoc);
    glBindVertexArray(_shader2D.vao);
    glBindBuffer(GL_ARRAY_BUFFER, _shader2D.vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, linePoints.size() * sizeof(vec2), linePoints.data());
    glDrawArrays(GL_LINES, 0, linePoints.size());
}

void Primitive::DrawCircle(const vec2 &pos, float radius, Color32 color) {

    _shader2D.program.Use();
    const mat4 transform = window.Projection() * glm::translate(vec3{pos, 0.0f}) * glm::scale(vec3{radius, radius, 1.0f});
    SetUniform(_shader2D.transformLoc, transform);
    color.SetUniformRGBA(_shader2D.colorLoc);
    _circle.Bind();
    _circle.Draw();
}

#pragma endregion
} // namespace Engine