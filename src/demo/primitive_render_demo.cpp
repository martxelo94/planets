#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "primitive_render_demo.hpp"
#include "engine/core/debug.hpp"
#include "engine/core/json_utility.hpp"
#include "engine/core/scene_manager.hpp"
#include "engine/graphics/color.hpp"
#include "engine/graphics/primitive.hpp"
#include "engine/core/window.hpp"
#include "engine/graphics/shader.hpp"
#include "engine/graphics/mesh_3d.hpp"
#include "engine/graphics/mesh_2d.hpp"
#include "engine/defines.hpp"
#include "engine/core/random.hpp"
#include "engine/core/input/mouse_device.hpp"
#include "engine/core/debug.hpp"
#include "engine/graphics/text.hpp"

namespace Demo {

using namespace Engine;

ADD_SCENE(PrimitiveRenderDemo)

void PrimitiveRenderDemo::Init() {
    FromFile(ResourcesPath("json/scenes/primitive_render_demo.json").c_str());

    // glDisable(GL_CULL_FACE);
    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    _basicShape2D = Mesh2D::Circle(vec3{-1, 0, 0}, 0.5f, 32);
    _basicShape3D = Mesh3D::Cube({}, {1, 1, 1});

    Shader shaders[2];
    shaders[0].Compile(ResourcesPath("shaders/glsl330/basic_3d.vs").c_str(), GL_VERTEX_SHADER);
    shaders[1].Compile(ResourcesPath("shaders/glsl330/basic.fs").c_str(), GL_FRAGMENT_SHADER);
    _basicShader3D.Compile(shaders, 2);
    shaders[0].Free();
    shaders[0].Compile(ResourcesPath("shaders/glsl330/basic_2d.vs").c_str(), GL_VERTEX_SHADER);
    _basicShader2D.Compile(shaders, 2);
    shaders[0].Free();
    shaders[1].Free();

    {
        const float width = window.GetWidth();
        const float height = window.GetHeight();
        randomScreenPoints.reserve(100);
        for (int i = 0; i < randomScreenPoints.capacity(); ++i) {
            randomScreenPoints.push_back({GetRandomValue(0.0f, width),
                                          GetRandomValue(0.0f, height)});
        }
    }

    // CAMERA ======================
    window.SetInputMode(GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_BLEND); // Does not work with G-BUFFER!!!
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
}

void PrimitiveRenderDemo::Free() {
    _basicShader2D.Free();
    _basicShape2D.Free();
    _basicShader3D.Free();
    _basicShape3D.Free();

    ToFile(ResourcesPath("json/scenes/primitive_render_demo.json").c_str());
}

void PrimitiveRenderDemo::Update() {
    cameraController.Update();
}

void PrimitiveRenderDemo::Draw() {
    glClearColor(0.6f, 0.2f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // _basicShader3D.Use();
    // _basicShape3D.Bind();
    // _basicShape3D.Draw();

    // _basicShader2D.Use();
    // _basicShape2D.Bind();
    // _basicShape2D.Draw();

    // const int circleCount = 20;
    // for (int i = 0; i < circleCount; ++i) {
    //     vec2 p = vec2{window.GetSize()} * (float(i) / circleCount);
    //     primitive.DrawCircle(p, i);
    // }
    // primitive.DrawLine({{0, 0}, window.GetSize()});

    const int range = 20;
    const int halfRange = range / 2;
    for (int x = -halfRange; x < halfRange; ++x) {
        for (int z = -halfRange; z < halfRange; ++z) {
            vec3 scale = ((x % 10) == 0) || ((z % 10) == 0) ? vec3(0.3f) : vec3(0.1f);
            const float tint = 255 * 1.0f / range;
            Color32 color = Color32({x * tint, 0, z * tint, 255});
            primitive.DrawCube({x, 0, z}, scale, {}, color);
        }
    }

    primitive.SetViewProjection(camera.PerspectiveProjection() * camera.View());
    primitive.DrawCube({}, {10, 5, 3}, {});
    primitive.DrawGrid(camera, {10, 10});
    // primitive.DrawPoints(randomScreenPoints,5.0f, Color32::blue);
    // primitive.DrawCircle(mouse.GetPosition(), 20, Color32::white);
    // primitive.DrawCircle(mouse.GetPosition() - mouse.GetDeltaPosition(), 10, Color32::grey);
    primitive.DrawPoint(mouse.GetPosition(), 5.f, Color32::black);
    // primitive.DrawLine(randomScreenPoints, Color32::yellow);

    text.DrawFPS(20.f);
}

bool PrimitiveRenderDemo::ToFile(const char *path) const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(camera)] = JsonUtility::ToJson(camera);
    jsonObject[VAR_NAME(cameraController)] = JsonUtility::ToJson(cameraController);
    return JsonUtility::ToFile(path, jsonObject);
}
bool PrimitiveRenderDemo::FromFile(const char *path) {
    Json::Value jsonObject = JsonUtility::FromFile(path);
    if (jsonObject.isNull())
        return false;
    JsonUtility::FromJson(jsonObject[VAR_NAME(camera)], camera);
    JsonUtility::FromJson(jsonObject[VAR_NAME(cameraController)], cameraController);
    return true;
}
} // namespace Demo
