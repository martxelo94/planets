#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "primitive_render_demo.hpp"
#include "engine/core/debug.hpp"
#include "engine/core/scene_manager.hpp"
#include "engine/graphics/primitive.hpp"
#include "engine/core/window.hpp"
#include "engine/graphics/shader.hpp"
#include "engine/graphics/mesh_3d.hpp"
#include "engine/graphics/mesh_2d.hpp"

namespace Demo {

using namespace Engine;

SCENE_CREATOR(PrimitiveRenderDemo);

void PrimitiveRenderDemo::Init() {
    // glDisable(GL_CULL_FACE);
    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    _basicShape2D = Mesh2D::Circle(vec3{-1, 0, 0}, 0.5f, 32);
    _basicShape3D = Mesh3D::Cube({}, {1,1,1});

    Shader shaders[2];
    shaders[0].Compile(ResourcesPath("shaders/glsl330/basic_3d.vs").c_str(), GL_VERTEX_SHADER);
    shaders[1].Compile(ResourcesPath("shaders/glsl330/basic.fs").c_str(), GL_FRAGMENT_SHADER);
    _basicShader3D.Compile(shaders, 2);
    shaders[0].Free();
    shaders[0].Compile(ResourcesPath("shaders/glsl330/basic_2d.vs").c_str(), GL_VERTEX_SHADER);
    _basicShader2D.Compile(shaders, 2);
    shaders[0].Free();
    shaders[1].Free();
}

void PrimitiveRenderDemo::Free() {
    _basicShader2D.Free();
    _basicShape2D.Free();
    _basicShader3D.Free();
    _basicShape3D.Free();
}

void PrimitiveRenderDemo::Update() {
    // TODO: implement me
}

void PrimitiveRenderDemo::Draw() {
    glClearColor(0.6f, 0.2f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    _basicShader3D.Use();
    _basicShape3D.Bind();
    _basicShape3D.Draw();

    _basicShader2D.Use();
    _basicShape2D.Bind();
    _basicShape2D.Draw();

    const int circleCount = 20;
    for (int i = 0; i < circleCount; ++i) {
        vec2 p = vec2{window.GetSize()} * (float(i) / circleCount);
        primitive.DrawCircle(p, i);
    }
    primitive.DrawLine({{0, 0}, window.GetSize()});

}
} // namespace Demo
