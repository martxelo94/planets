// #include <glad/gl.h>
#include "primitive.hpp"
#include "math/types.hpp"
#include "mesh_2d.hpp"
#include "mesh_3d.hpp"
#include "shader.hpp"
#include "types.hpp"
#include "utility.hpp"
#include "camera_3d.hpp"
#include "texture_buffer.hpp"
#include "core/window.hpp"
#include "core/debug.hpp"
#include "core/file_system.hpp"

#include <glad/gl.h>

#define MAX_POINT_BUFFER_SIZE 1024

namespace Engine {

Primitive primitive;

void Primitive::Init() {
    Shader shaders[2];
    {
        // BASIC
        shaders[0].Compile(ResourcesPath("shaders/glsl330/primitive_2d.vs").c_str(), GL_VERTEX_SHADER);
        shaders[1].Compile(ResourcesPath("shaders/glsl330/primitive.fs").c_str(), GL_FRAGMENT_SHADER);
        _shader2D.program.Compile(shaders, 2);
        shaders[0].Free();
        _shader2D.colorLoc = _shader2D.program.GetUniformLocation(UNIFORM_COLOR);
        _shader2D.transformLoc = _shader3D.program.GetUniformLocation(UNIFORM_TRANSFORM);
        assert(_shader2D.program.Validate());

        shaders[0].Compile(ResourcesPath("shaders/glsl330/primitive_3d.vs").c_str(), GL_VERTEX_SHADER);
        debug.info("AQUI 2");
        _shader3D.program.Compile(shaders, 2);
        shaders[0].Free();
        _shader3D.colorLoc = _shader3D.program.GetUniformLocation(UNIFORM_COLOR);
        _shader3D.transformLoc = _shader3D.program.GetUniformLocation(UNIFORM_TRANSFORM);
        assert(_shader3D.program.Validate());
        shaders[1].Free();
    }
    {
        // TEXTURE
        shaders[0].Compile(ResourcesPath("shaders/glsl330/basic_texture_2d.vs").c_str(), GL_VERTEX_SHADER);
        shaders[1].Compile(ResourcesPath("shaders/glsl330/basic_texture.fs").c_str(), GL_FRAGMENT_SHADER);
        _shaderTexture2D.program.Compile(shaders, 2);
        shaders[0].Free();
        shaders[1].Free();
        _shaderTexture2D.transformLoc = _shaderTexture2D.program.GetUniformLocation(UNIFORM_TRANSFORM);
        _shaderTexture2D.textureLoc = _shaderTexture2D.program.GetUniformLocation(UNIFORM_DIFFUSE_TEXTURE);
        _shaderTexture2D.program.Use();
        SetUniform(_shaderTexture2D.textureLoc, 0);
        assert(_shaderTexture2D.program.Validate());
    }
    {
        // GRID
        shaders[0].Compile(ResourcesPath("shaders/glsl330/infinite_grid.vs").c_str(), GL_VERTEX_SHADER);
        shaders[1].Compile(ResourcesPath("shaders/glsl330/infinite_grid.fs").c_str(), GL_FRAGMENT_SHADER);
        _gridShader.program.Compile(shaders, 2);
        shaders[0].Free();
        shaders[1].Free();

        _gridShader.vpLoc = _gridShader.program.GetUniformLocation("vp");
        _gridShader.cameraPosLoc = _gridShader.program.GetUniformLocation("cameraPos");
        _gridShader.gridSizeLoc = _gridShader.program.GetUniformLocation("gridSize");
        _gridShader.cellSizeLoc = _gridShader.program.GetUniformLocation("cellSize");
        _gridShader.colorThickLoc = _gridShader.program.GetUniformLocation("colorThick");
        _gridShader.colorThinLoc = _gridShader.program.GetUniformLocation("colorThin");
        _gridShader.minPixelsBetweenCellsLoc = _gridShader.program.GetUniformLocation("minPixelsBetweenCells");
        _gridShader.alphaThresholdLoc = _gridShader.program.GetUniformLocation("alphaThreshold");
        assert(_gridShader.program.Validate());
        glGenVertexArrays(1, &_gridShader.vao);
    }

    {
        // DYNAMIC BUFFERS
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

    _quad3D.Init(Mesh3D::Quad({}, {0, 0, 1}, {1, 1}));
    _quad2D.Init(Mesh2D::Quad({}, 1, 1));
    _cube.Init(Mesh3D::Cube({}, {1, 1, 1}));
    const int SLICES = 24;
    const int RINGS = 16;
    const int SLICES_3D = 64;
    _sphereSimple.Init(Mesh3D::SphereSimple({}, 1.0f, RINGS, SLICES));
    _circle3D.Init(Mesh3D::Circle({}, 1.0f, SLICES_3D));
    _circle2D.Init(Mesh2D::Circle({}, 1, SLICES));
    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}
void Primitive::Free() {
    _shader2D.program.Free();
    _shader3D.program.Free();
    _shaderTexture2D.program.Free();
    _gridShader.program.Free();

    glDeleteVertexArrays(1, &_shader2D.vao);
    glDeleteBuffers(1, &_shader2D.vbo);
    glDeleteVertexArrays(1, &_shader3D.vao);
    glDeleteBuffers(1, &_shader3D.vbo);
    glDeleteVertexArrays(1, &_gridShader.vao);

    _quad3D.Free();
    _quad2D.Free();
    _cube.Free();
    _sphereSimple.Free();
    _circle3D.Free();
    _circle2D.Free();
}
#pragma region WORLD SPACE DRAW

void Primitive::DrawMesh(const MeshBuffer &mb, const vec3 &pos, const vec3 &scale, const vec3 &rotation, Color32 color) {
    mat4 mvp = _vp * glm::translate(pos) *
               mat4(quat(rotation)) *
               glm::scale(scale);
    _shader3D.program.Use();
    SetUniform(_shader3D.transformLoc, mvp);
    color.SetUniformRGBA(_shader3D.colorLoc);
    mb.Bind();
    mb.Draw(_glDrawMode);
}

void Primitive::DrawPoint(const vec3 &point, float size, Color32 color) {
    DrawPoints(std::vector<vec3>{point}, size, color);
}

void Primitive::DrawPoints(const std::vector<vec3> &points, float size, Color32 color) {
    if (points.empty())
        return;
    glEnable(GL_PROGRAM_POINT_SIZE);
    glPointSize(size);
    _shader3D.program.Use();
    SetUniform(_shader3D.transformLoc, _vp);
    color.SetUniformRGBA(_shader3D.colorLoc);
    glBindVertexArray(_shader3D.vao);
    glBindBuffer(GL_ARRAY_BUFFER, _shader3D.vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, points.size() * sizeof(vec3), points.data());
    glDrawArrays(GL_POINTS, 0, points.size());
}
void Primitive::DrawLine(const std::vector<vec3> &linePoints, float lineWidth, Color32 color) {
    if (linePoints.empty())
        return;
    glLineWidth(lineWidth);
    _shader3D.program.Use();
    SetUniform(_shader3D.transformLoc, _vp);
    color.SetUniformRGBA(_shader3D.colorLoc);
    glBindVertexArray(_shader3D.vao);
    glBindBuffer(GL_ARRAY_BUFFER, _shader3D.vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, linePoints.size() * sizeof(vec3), linePoints.data());
    glDrawArrays(GL_LINE_STRIP, 0, linePoints.size());
}
void Primitive::DrawQuad(const vec3 &pos, const vec3 &scale,
                         const vec3 &faceDirection, Color32 color, bool drawBackFace) {
    glDisable(GL_CULL_FACE);
    const vec3 quadDefaultDirection = {0, 0, 1};
    mat4 mvp = _vp * glm::translate(pos) *
               mat4(quat(quadDefaultDirection, faceDirection)) *
               glm::scale(scale);
    _shader3D.program.Use();
    SetUniform(_shader3D.transformLoc, mvp);
    color.SetUniformRGBA(_shader3D.colorLoc);
    _quad3D.Bind();
    _quad3D.Draw(_glDrawMode);
    glEnable(GL_CULL_FACE);
}
void Primitive::DrawCircle(const vec3 &pos, float radius, const vec3 &faceDirection, Color32 color) {
    glDisable(GL_CULL_FACE);
    const vec3 circleDefaultDirection = {0, 0, 1};
    mat4 mvp = _vp * glm::translate(pos) *
               mat4(quat(circleDefaultDirection, faceDirection)) *
               glm::scale(vec3{radius});
    _shader3D.program.Use();
    SetUniform(_shader3D.transformLoc, mvp);
    color.SetUniformRGBA(_shader3D.colorLoc);
    _circle3D.Bind();
    _circle3D.DrawArrays(_glDrawMode);
    glEnable(GL_CULL_FACE);
}
void Primitive::DrawCube(const vec3 &pos, const vec3 &scale,
                         const vec3 &rotationRadianAngles, Color32 color) {
    mat4 mvp = _vp * glm::translate(pos) *
               mat4(quat(rotationRadianAngles)) *
               glm::scale(scale);
    _shader3D.program.Use();
    SetUniform(_shader3D.transformLoc, mvp);
    color.SetUniformRGBA(_shader3D.colorLoc);
    _cube.Bind();
    _cube.Draw(_glDrawMode);
}

void Primitive::DrawSphere(const vec3 &pos, float radius, Color32 color) {
    mat4 mvp = _vp * glm::translate(pos) * glm::scale(vec3{radius});
    _shader3D.program.Use();
    SetUniform(_shader3D.transformLoc, mvp);
    color.SetUniformRGBA(_shader3D.colorLoc);
    _sphereSimple.Bind();
    _sphereSimple.Draw(_glDrawMode);
}

void Primitive::DrawGrid(const vec3 &cameraPos, float cellSize, float gridSize, Color32 colorThick, Color32 colorThin) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_CULL_FACE);

    _gridShader.program.Use();
    SetUniform(_gridShader.vpLoc, _vp);
    SetUniform(_gridShader.cameraPosLoc, cameraPos);
    SetUniform(_gridShader.cellSizeLoc, cellSize);
    SetUniform(_gridShader.gridSizeLoc, gridSize);
    SetUniform(_gridShader.alphaThresholdLoc, 0.1f);
    colorThick.SetUniformRGBA(_gridShader.colorThickLoc);
    colorThin.SetUniformRGBA(_gridShader.colorThinLoc);
    glBindVertexArray(_gridShader.vao);
    glDrawArrays(GL_TRIANGLES, 0, 6);

    glEnable(GL_CULL_FACE);
}
#pragma endregion

#pragma region SCREEN SPACE DRAW
void Primitive::DrawPoint(const vec2 &point, float size, Color32 color) {
    DrawPoints(std::vector<vec2>{point}, size, color);
}
void Primitive::DrawPoints(const std::vector<vec2> &points, float size, Color32 color) {
    if (points.empty())
        return;
    glEnable(GL_PROGRAM_POINT_SIZE);
    glPointSize(size);
    _shader2D.program.Use();
    SetUniform(_shader2D.transformLoc, window.Projection());
    color.SetUniformRGBA(_shader2D.colorLoc);
    glBindVertexArray(_shader2D.vao);
    glBindBuffer(GL_ARRAY_BUFFER, _shader2D.vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, points.size() * sizeof(vec2), points.data());
    glDrawArrays(GL_POINTS, 0, points.size());
}

void Primitive::DrawLine(const std::vector<vec2> &linePoints, float lineWidth, Color32 color) {
    if (linePoints.empty())
        return;
    glLineWidth(lineWidth);
    _shader2D.program.Use();
    SetUniform(_shader2D.transformLoc, window.Projection());
    color.SetUniformRGBA(_shader2D.colorLoc);
    glBindVertexArray(_shader2D.vao);
    glBindBuffer(GL_ARRAY_BUFFER, _shader2D.vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, linePoints.size() * sizeof(vec2), linePoints.data());
    glDrawArrays(GL_LINE_STRIP, 0, linePoints.size());
}
void Primitive::DrawQuad(const vec2 &pos, const vec2 &scale, float rotation, Color32 color) {
    glDisable(GL_DEPTH_TEST);
    _shader2D.program.Use();
    const mat4 transform = window.Projection() * glm::translate(vec3{pos, 0.0f}) *
                           glm::rotate(mat4(1.0f), glm::radians(rotation), vec3{0, 0, 1}) *
                           glm::scale(vec3{scale, 1.0f});
    SetUniform(_shader2D.transformLoc, transform);
    color.SetUniformRGBA(_shader2D.colorLoc);
    _quad2D.Bind();
    _quad2D.Draw(_glDrawMode);
    glEnable(GL_DEPTH_TEST);
}
void Primitive::DrawQuad(const vec2 &pos, const vec2 &scale, float rotation, const TextureBuffer &texture) {
    glDisable(GL_DEPTH_TEST);
    _shaderTexture2D.program.Use();
    const mat4 transform = window.Projection() * glm::translate(vec3{pos, 0.0f}) *
                           glm::rotate(mat4(1.0f), glm::radians(rotation), vec3{0, 0, 1}) *
                           glm::scale(vec3{scale, 1.0f});
    SetUniform(_shaderTexture2D.transformLoc, transform);
    texture.Bind(0);
    _quad2D.Bind();
    _quad2D.Draw(_glDrawMode);
    glEnable(GL_DEPTH_TEST);
}
void Primitive::DrawCircle(const vec2 &pos, float radius, Color32 color) {
    glDisable(GL_DEPTH_TEST);
    _shader2D.program.Use();
    const mat4 transform = window.Projection() * glm::translate(vec3{pos, 0.0f}) * glm::scale(vec3{radius, radius, 1.0f});
    SetUniform(_shader2D.transformLoc, transform);
    color.SetUniformRGBA(_shader2D.colorLoc);
    _circle2D.Bind();
    _circle2D.Draw(_glDrawMode);
    glEnable(GL_DEPTH_TEST);
}
void Primitive::DrawWorldAxis(const mat3 &cameraView, const vec2 &screenPos, float axisLengthSreen, float axisWidthScreen) const {
    glDisable(GL_DEPTH_TEST);
    _shader3D.program.Use();
    _cube.Bind();
    mat4 translate, scale, mvp, proj;
    proj = window.Projection(-axisLengthSreen, axisLengthSreen) * glm::translate(vec3{screenPos, 0}) * mat4(cameraView);
    // X
    translate = glm::translate(vec3{axisLengthSreen * 0.5f, 0, 0});
    scale = glm::scale(vec3{axisLengthSreen, axisWidthScreen, axisWidthScreen});
    mvp = proj * translate * scale;
    SetUniform(_shader3D.transformLoc, mvp);
    Color32::red.SetUniformRGBA(_shader3D.colorLoc);
    _cube.Draw(_glDrawMode);
    // Y
    translate = glm::translate(vec3{0, axisLengthSreen * 0.5f, 0});
    scale = glm::scale(vec3{axisWidthScreen, axisLengthSreen, axisWidthScreen});
    mvp = proj * translate * scale;
    SetUniform(_shader3D.transformLoc, mvp);
    Color32::green.SetUniformRGBA(_shader3D.colorLoc);
    _cube.Draw(_glDrawMode);
    // Z
    translate = glm::translate(vec3{0, 0, axisLengthSreen * 0.5f});
    scale = glm::scale(vec3{axisWidthScreen, axisWidthScreen, axisLengthSreen});
    mvp = proj * translate * scale;
    SetUniform(_shader3D.transformLoc, mvp);
    Color32::blue.SetUniformRGBA(_shader3D.colorLoc);
    _cube.Draw(_glDrawMode);
    glEnable(GL_DEPTH_TEST);
}

#pragma endregion
} // namespace Engine