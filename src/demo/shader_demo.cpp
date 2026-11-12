// #include <glad/gl.h>
// #include <GLFW/glfw3.h>
#include "shader_demo.hpp"
#include "editor/imgui_utility.hpp"
#include "engine/core/debug.hpp"
#include "engine/core/json_utility.hpp"
#include "engine/core/layer_manager.hpp"
#include "engine/graphics/color.hpp"
#include "engine/graphics/primitive.hpp"
#include "engine/core/window.hpp"
#include "engine/graphics/shader.hpp"
#include "engine/graphics/mesh_3d.hpp"
#include "engine/graphics/mesh_2d.hpp"
#include "engine/defines.hpp"
#include "engine/core/random.hpp"
#include "engine/core/input/mouse_device.hpp"
#include "engine/core/file_system.hpp"
#include "engine/graphics/text.hpp"
#include "engine/graphics/postprocessing.hpp"

#define JSON_PATH "json/scenes/shader_demo.json"

namespace Demo {

using namespace Engine;

ADD_LAYER(ShaderDemo)

void ShaderDemo::Init() {
    FromFile(ResourcesPath(JSON_PATH).c_str());

    // glDisable(GL_CULL_FACE);
    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    _basicShape2D.Init(Mesh2D::Circle(vec3{-1, 0, 0}, 0.5f, 32));
    _basicShape3D.Init(Mesh3D::Cube({}, {1, 1, 1}));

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
        const vec3 range = {20, 20, 20};
        const vec3 hr = range * 0.5f;
        const vec3 pos = {100, 0, -100};
        randomWorldPoints.reserve(100);
        for (int i = 0; i < randomWorldPoints.capacity(); ++i) {
            const vec3 p = vec3{GetRandomValue(-hr.x, hr.x),
                                GetRandomValue(-hr.y, hr.y),
                                GetRandomValue(-hr.z, hr.z)};
            randomWorldPoints.push_back(pos + p);
        }
    }

    // CAMERA ======================
    postprocessing.SetCameraFarUniforms(camera.far);
    postprocessing.SetCameraNearUniforms(camera.near);
    // window.SetInputMode(GLFW_CURSOR, GLFW_CURSOR_DISABLED); // NO FUCIONA EN LINUX?!?!
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_BLEND); // Does not work with G-BUFFER!!!
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    backgroundColor.SetClearColor();
}

void ShaderDemo::Free() {
    _basicShader2D.Free();
    _basicShape2D.Free();
    _basicShader3D.Free();
    _basicShape3D.Free();

    ToFile(ResourcesPath(JSON_PATH).c_str());
}

void ShaderDemo::Update() {
    cameraController.Update();
}

void ShaderDemo::Draw() {

    // glBindFramebuffer(GL_FRAMEBUFFER, 0);
    // glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    // postprocessing.StartFrameBuffer();

    DrawScene3D();
    DrawScene2D();

    // postprocessing.Draw();
}
void ShaderDemo::DrawScene3D() {

    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    primitive.SetViewProjection(camera.PerspectiveProjection() * camera.View());
    // _basicShader3D.Use();
    // _basicShape3D.Bind();
    // _basicShape3D.Draw();

    // GRID OF CUBES
    const Color32 colorThick = Color32::white - backgroundColor;
    const Color32 colorThin = Color{Color(colorThick) * 0.5f};
    primitive.DrawGrid(camera.position, 1, 1000, colorThick, colorThin);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_CULL_FACE);
    const int range = 20;
    const int halfRange = range / 2;
    for (int x = -halfRange; x < halfRange; ++x) {
        for (int z = -halfRange; z < halfRange; ++z) {
            vec3 scale = ((x % 10) == 0) || ((z % 10) == 0) ? vec3(0.3f) : vec3(0.1f);
            const float tint = 255 * 1.0f / range;
            Color32 color = Color32::vec{x * tint, 0, z * tint, 255};
            primitive.DrawCube({x, 0, z}, scale, {}, color);
        }
    }

    // 3D PRIMITIVES
    primitive.DrawCube({100, 0, 100}, {1, 1, 1}, {}, Color32::white);
    primitive.DrawCube({100, 20, 100}, {10, 5, 3}, {45, 0, 0}, Color32::red);
    primitive.DrawCube({100, -20, 100}, {10, 5, 3}, {0, 35, 0}, Color32::green);
    primitive.DrawQuad({-100, 0, 100}, {10, 5, 1}, {1, 0, 0}, Color32::red, true);
    primitive.DrawQuad({-100, 20, 100}, {10, 5, 1}, {1, 1, 0}, Color32::yellow, true);
    primitive.DrawQuad({-100, -20, 100}, {10, 5, 1}, {1, 1, 1}, Color32::white, true);
    primitive.DrawSphere({-100, 0, -100}, 10);
    primitive.DrawPoints(randomWorldPoints, 2.0f, Color32::blue);
    primitive.DrawLine(randomWorldPoints, 1.0f, Color32::yellow);
}
void ShaderDemo::DrawScene2D() {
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
    const Color32 colorThick = Color32::white - backgroundColor;

    primitive.DrawPoint(mouse.GetPosition(), 5.f, colorThick);
    for (int i = 0; i < range; ++i) {
        const float t = float(i) / range;
        const vec2 pos = glm::mix(vec2{0, 50}, vec2{window.GetWidth(), 50}, t);
        Color32 color = glm::mix((Color32::vec)Color32::green, Color32::red, t);
        float rotation = 360.0f * t;
        primitive.DrawQuad(pos, {20, 10}, rotation, color);
    }
    // primitive.DrawLine(randomScreenPoints, Color32::yellow);
    text.Draw(typeid(ShaderDemo).name(), {0, window.GetHeight()}, 20, Color32::white);
    text.DrawFPS({0, window.GetHeight() - 20}, 20.f);
}
#pragma region JSON
Json::Value ShaderDemo::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(backgroundColor)] = JsonUtility::ToJson(backgroundColor);
    jsonObject[VAR_NAME(camera)] = JsonUtility::ToJson(camera);
    jsonObject[VAR_NAME(cameraController)] = JsonUtility::ToJson(cameraController);
    return jsonObject;
}
void ShaderDemo::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(backgroundColor)], backgroundColor);
    JsonUtility::FromJson(jsonObject[VAR_NAME(camera)], camera);
    JsonUtility::FromJson(jsonObject[VAR_NAME(cameraController)], cameraController);
}

bool ShaderDemo::ToFile(const char *path) const {
    Json::Value jsonObject = ToJson();
    return JsonUtility::ToFile(path, jsonObject);
}
bool ShaderDemo::FromFile(const char *path) {
    Json::Value jsonObject = JsonUtility::FromFile(path);
    if (jsonObject.isNull())
        return false;
    FromJson(jsonObject);
    return true;
}
#pragma endregion

#pragma region EDITOR
#if DEBUG_MODE
void ShaderDemo::Edit() {
    IMGUI_UTILITY_EDIT_JSON("Json")
}
#endif
#pragma endregion
} // namespace Demo
