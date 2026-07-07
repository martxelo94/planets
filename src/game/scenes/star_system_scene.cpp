// #include "assets/asset_library.hpp"
#include "engine/core/debug.hpp"
#include "engine/core/input/keybinds.hpp"
// #include "engine/core/input/keyboard_device.hpp"
#include "engine/core/scene_manager.hpp"
#include "engine/core/time.hpp"
#include "engine/defines.hpp"
#include "engine/graphics/light.hpp"
#include "engine/graphics/shader.hpp"
#include "engine/graphics/texture_buffer.hpp"
#include "engine/graphics/types.hpp"
#include "engine/graphics/primitive.hpp"
#include "engine/graphics/mesh_3d.hpp"
#include "engine/graphics/utility.hpp"
#include "engine/graphics/text.hpp"
#include "star_system_scene.hpp"
#include "game/astros/system_model_astro.hpp"
#include "game/generator/generator.hpp"

#include <GLFW/glfw3.h>
#include <algorithm>

#define SELECT_PARENT_ASTRO "sel.up"
#define SELECT_CHILD_ASTRO  "sel.down"
#define SELECT_NEXT_SIBLING "sel.right"
#define SELECT_PREV_SIBLING "sel.left"

#define JSON_PATH "json/scenes/star_system_scene.json"

namespace Game {

    ADD_SCENE(StarSystemScene)

#pragma region SCENE

void StarSystemScene::Init() {

    debug.info("%s:%s", typeid(StarSystemScene).name(), __FUNCTION__);

    // KEYBINDS
    if (!keybinds.HasAction(SELECT_PARENT_ASTRO)) {
        keybinds.AddKeyCombination(
            SELECT_PARENT_ASTRO,
            {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_LEFT_CONTROL},
             {Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_UP}});
        keybinds.AddKeyCombination(
            SELECT_PARENT_ASTRO,
            {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_I}});
    }
    if (!keybinds.HasAction(SELECT_CHILD_ASTRO)) {
        keybinds.AddKeyCombination(
            SELECT_CHILD_ASTRO,
            {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_LEFT_CONTROL},
             {Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_DOWN}});
        keybinds.AddKeyCombination(
            SELECT_CHILD_ASTRO,
            {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_K}});
    }
    if (!keybinds.HasAction(SELECT_NEXT_SIBLING)) {
        keybinds.AddKeyCombination(
            SELECT_NEXT_SIBLING,
            {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_LEFT_CONTROL},
             {Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_RIGHT}});
        keybinds.AddKeyCombination(
            SELECT_NEXT_SIBLING,
            {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_L}});
    }
    if (!keybinds.HasAction(SELECT_PREV_SIBLING)) {
        keybinds.AddKeyCombination(
            SELECT_PREV_SIBLING,
            {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_LEFT_CONTROL},
             {Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_LEFT}});
        keybinds.AddKeyCombination(
            SELECT_PREV_SIBLING,
            {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_J}});
    }
    // GRAPHICS INITIALIZATION
    {

        // graphics.sphereMeshBuffer = Mesh::Sphere({}, 1.0f, 16, 20);
        graphics.sphereMeshBuffer = Mesh3D::Quad({}, 1, 1);
        // GLOBAL MATERIAL
        // TODO: material per astro

        // TODO: guardar las texturas y en un asset library
        graphics.diffuseTexture = TextureBuffer::CreateColorTextureBuffer(Color32::white);
        graphics.normalTexture = TextureBuffer::CreateColorTextureBuffer(Color32::blue);
        graphics.specularTexture = TextureBuffer::CreateColorTextureBuffer(Color32::grey);
        graphics.globalMaterial.diffuseTexture = graphics.diffuseTexture;
        graphics.globalMaterial.normalsTexture = graphics.normalTexture;
        graphics.globalMaterial.specularTexture = graphics.specularTexture;

        // SHADER

        Shader shaders[2];
        shaders[0].Compile(ResourcesPath("shaders/glsl330/lighting.vs").c_str(), GL_VERTEX_SHADER);
        shaders[1].Compile(ResourcesPath("shaders/glsl330/lighting.fs").c_str(), GL_FRAGMENT_SHADER);
        graphics.lightingShader.Compile(shaders, 2);
        graphics.shaderLocs.mvp = graphics.lightingShader.GetUniformLocation(UNIFORM_MVP);
        graphics.shaderLocs.mv = graphics.lightingShader.GetUniformLocation(UNIFORM_MV);
        graphics.shaderLocs.ambientColor = graphics.lightingShader.GetUniformLocation(UNIFORM_AMBIENT_COLOR);
        graphics.shaderLocs.lightCount = graphics.lightingShader.GetUniformLocation("lightCount");
        Material::GetUniformLocations(graphics.lightingShader, graphics.shaderLocs.material);
        for (int i = 0; i < graphics.shaderLocs.lights.size(); ++i)
            PointLight::GetUniformLocations(graphics.lightingShader, i, graphics.shaderLocs.lights[i]);

        graphics.lightingShader.Use();
        graphics.ambientColor.SetUniformRGB(graphics.shaderLocs.ambientColor);
        ShaderProgram::Unuse();
    }
    // DEFAULT CAMERA
    camera.fovy = 45;
    camera.position = {0, 10, -10};
    camera.up = {0, 1, 0};

    FromFile(ResourcesPath(JSON_PATH).c_str());

    Generate();
    FocusAstro(mainAstro);
}

void StarSystemScene::Free() {

    keybinds.RemoveKeyAction(SELECT_PARENT_ASTRO);
    keybinds.RemoveKeyAction(SELECT_CHILD_ASTRO);
    keybinds.RemoveKeyAction(SELECT_NEXT_SIBLING);
    keybinds.RemoveKeyAction(SELECT_PREV_SIBLING);

    graphics.lightingShader.Free();

    graphics.diffuseTexture.Free();
    graphics.normalTexture.Free();
    graphics.specularTexture.Free();

    graphics.sphereMeshBuffer.Free();

    Clear();
    ToFile(ResourcesPath(JSON_PATH).c_str());
#if DEBUG_MODE
    JsonUtility::ToFile(TestResourcesPath(
                            "json/star_system_scene_astoData.json")
                            .c_str(),
                        astroData.ToJson());
#endif
}

void StarSystemScene::Update() {
    // debug.info("%s:%s", typeid(StarSystemScene).name(), __FUNCTION__);

    SelectFocusAstro();
    cameraController.Update();
    vec3 currentFocusedPos;
    if (focusedAstro != nullptr)
        currentFocusedPos = focusedAstro->instance.position;
    if (mainAstro != nullptr) {
        mainAstro->UpdateOrbitPosition(showOrbitDepth, Engine::time.time,
                                       vec3_zero);
        UpdateAstroModelTransforms();
    }
    if (focusedAstro != nullptr)
        focusedAstroMovement = focusedAstro->instance.position - currentFocusedPos;
    UpdateCameraOrbit();

    UpdateLights();
}

void StarSystemScene::Draw() {
    // debug.info("%s:%s", typeid(StarSystemScene).name(), __FUNCTION__);

    glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    text.Draw(VAR_NAME(StarSystemScene), {}, 1.0f, Color32::white);

    const mat4 proj = camera.PerspectiveProjection();
    const mat4 view = camera.View();
    const mat4 vp = proj * view;
    graphics.lightingShader.Use();
    graphics.sphereMeshBuffer.Bind();
    graphics.globalMaterial.SetUniforms(graphics.shaderLocs.material);
    graphics.ambientColor.SetUniformRGB(graphics.shaderLocs.ambientColor);
    SetLightsUniforms();

    assert(astroModelTransforms.size() == astroInstances.size());
    for (int i = 0; i < astroModelTransforms.size(); ++i) {
        const mat4 mvp = vp * astroModelTransforms[i];
        const mat4 mv = view * astroModelTransforms[i];
        SetUniform(graphics.shaderLocs.mvp, mvp);
        SetUniform(graphics.shaderLocs.mv, mv);

        graphics.sphereMeshBuffer.Draw();
    }
    if (mainAstro != nullptr) {

        // mainAstro->Draw(showOrbitDepth);
        // mainAstro->DrawOrbitLine(showOrbitDepth);
    }
    // primitive.DrawGrid({100, 100}, 1);
}

#pragma endregion

#pragma region UTILITY
void StarSystemScene::CreateLights(const SystemModelAstro &astro) {
    if (astro.instance.data.type == AstroType::STAR) {
        PointLight l; // TODO
        l.position = astro.instance.position;
        l.diffuse = l.specular = Color32::white;
        l.attenuation = {};
        graphics.lights.push_back(l);
        lightSourceAstros.push_back(&astro.instance);
    }
    for (int i = 0; i < astro.children.size(); ++i)
        CreateLights(*astro.children[i]);
}
// update on shader
void StarSystemScene::UpdateLights() {
    assert(graphics.lights.size() == lightSourceAstros.size());
    for (int i = 0; i < graphics.lights.size(); ++i) {
        graphics.lights[i].position = lightSourceAstros[i]->position;
    }
}
void StarSystemScene::SetLightsUniforms() const {
    assert(graphics.lights.size() == lightSourceAstros.size());
    SetUniform(graphics.shaderLocs.lightCount, graphics.lights.size());
    for (int i = 0; i < graphics.lights.size(); ++i) {
        graphics.lights[i].SetUniforms(graphics.shaderLocs.lights[i]);
    }
}
void StarSystemScene::UpdateCameraOrbit() {
    if (focusedAstro == nullptr)
        return;
    camera.target += focusedAstroMovement;
    camera.position += focusedAstroMovement;
}
void StarSystemScene::SelectFocusAstro() {
    const SystemModelAstro *currentFocusedAstro = focusedAstro;
    if (keybinds.IsKeyPressed(SELECT_PARENT_ASTRO)) {
        if (currentFocusedAstro == nullptr) {
            currentFocusedAstro = mainAstro;
        } else {
            currentFocusedAstro = currentFocusedAstro->parent
                                      ? currentFocusedAstro->parent
                                      : currentFocusedAstro;
        }
    }
    if (keybinds.IsKeyPressed(SELECT_CHILD_ASTRO)) {
        if (currentFocusedAstro == nullptr) {
            currentFocusedAstro = mainAstro;
        } else {
            currentFocusedAstro = currentFocusedAstro->children.empty()
                                      ? currentFocusedAstro
                                      : currentFocusedAstro->children.front();
        }
    }
    if (keybinds.IsKeyPressed(SELECT_NEXT_SIBLING)) {
        if (currentFocusedAstro == nullptr) {
            currentFocusedAstro = mainAstro;
        } else {
            if (currentFocusedAstro->parent) {
                auto it = std::find(currentFocusedAstro->parent->children.cbegin(),
                                    currentFocusedAstro->parent->children.cend(),
                                    currentFocusedAstro);
                it = std::next(it) < currentFocusedAstro->parent->children.cend()
                         ? std::next(it)
                         : currentFocusedAstro->parent->children.cbegin();
                currentFocusedAstro = *it;
            }
        }
    }
    if (keybinds.IsKeyPressed(SELECT_PREV_SIBLING)) {
        if (currentFocusedAstro == nullptr) {
            currentFocusedAstro = mainAstro;
        } else {
            if (currentFocusedAstro->parent) {
                auto it = std::find(currentFocusedAstro->parent->children.cbegin(),
                                    currentFocusedAstro->parent->children.cend(),
                                    currentFocusedAstro);
                it = std::prev(it) >= currentFocusedAstro->parent->children.cbegin()
                         ? std::prev(it)
                         : std::prev(currentFocusedAstro->parent->children.cend());
                currentFocusedAstro = *it;
            }
        }
    }
    if (focusedAstro == currentFocusedAstro)
        return;

#if DEBUG_MODE
    debug.info("Astro %s selected",
               currentFocusedAstro != nullptr
                   ? currentFocusedAstro->instance.data.name.c_str()
                   : "NULL");
#endif
    FocusAstro(currentFocusedAstro);
}
void StarSystemScene::FocusAstro(const SystemModelAstro *systemModelAstro) {
    prevFocusedAstro = focusedAstro;
    focusedAstro = systemModelAstro;
    if (focusedAstro == nullptr)
        return;
    vec3 astroPos = systemModelAstro->instance.position;
    vec3 direction = glm::normalize(astroPos);
    if (focusedAstro->parent == nullptr)
        direction = {0, 0, 1};
    float dist = systemModelAstro->instance.size *
                 systemModelAstro->instance.data.radius * 2;
    vec3 pos = astroPos + direction * dist;
    camera.position = pos;
    camera.target = astroPos;
}
void StarSystemScene::UpdateAstroModelTransforms() {
    astroModelTransforms.clear();
    UpdateAstroModelTransforms(*mainAstro);
}
void StarSystemScene::UpdateAstroModelTransforms(const SystemModelAstro &astro) {
    astroModelTransforms.push_back(astro.instance.GetTransform());
    for (int i = 0; i < astro.children.size(); ++i) {
        const SystemModelAstro &child = *astro.children[i];
        UpdateAstroModelTransforms(child);
    }
}
#pragma endregion

#pragma region GENERATION
void StarSystemScene::Generate() {
    // load AstroData
    float mass = generator.config.mainAstroMassRange.GetRandomValue();
    astroData = AstroData::Generate(mass, generator.config.maxRecursionDepth);
    int astroCount = astroData.GetTreeAstroCount();
    astroInstances.reserve(astroCount);
    systemModelAstros.reserve(astroCount);
    astroModelTransforms.reserve(astroCount);
    mainAstro = &GenerateAstroTree(astroData);

    graphics.lights.clear();
    lightSourceAstros.clear();
    CreateLights(*mainAstro);
}
SystemModelAstro &StarSystemScene::GenerateAstroTree(const AstroData &data) {
    astroInstances.push_back(UntiledAstroInstance(data));
    UntiledAstroInstance &instance = astroInstances.back();
    instance.Generate();
    systemModelAstros.push_back(SystemModelAstro(instance));
    SystemModelAstro &systemModel = systemModelAstros.back();
    systemModel.SetModelOrbitRadius(data.orbitRadius);
    for (int i = 0; i < data.children.size(); ++i) {
        SystemModelAstro &childModel = GenerateAstroTree(data.children[i]);
        // childModel->SetModelOrbitRadius(data.radius + data.children[i].radius);
        systemModel.AddChild(childModel);
    }
    return systemModel;
}
void StarSystemScene::Clear() {
    astroInstances.clear();
    systemModelAstros.clear();
    mainAstro = nullptr;
    focusedAstro = nullptr;
    graphics.lights.clear();
    lightSourceAstros.clear();
}
// void StarSystemScene::DrawAstroTree(const SystemModelAstro &astroModel) const
// {}
#pragma endregion

#pragma region FILE IO
bool StarSystemScene::ToFile(const char *path) const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(camera)] = JsonUtility::ToJson(camera);
    jsonObject[VAR_NAME(cameraController)] =
        JsonUtility::ToJson(cameraController);
    jsonObject[VAR_NAME(sizeLogaritmicScale)] =
        JsonUtility::ToJson(sizeLogaritmicScale);
    jsonObject[VAR_NAME(distanceLogaritmicScale)] =
        JsonUtility::ToJson(distanceLogaritmicScale);
    jsonObject[VAR_NAME(modelOrbitRadiusMultiplier)] =
        JsonUtility::ToJson(modelOrbitRadiusMultiplier);
    jsonObject[VAR_NAME(modelMiniatureSizeRatio)] =
        JsonUtility::ToJson(modelMiniatureSizeRatio);
    jsonObject[VAR_NAME(showOrbitDepth)] = JsonUtility::ToJson(showOrbitDepth);
    jsonObject[VAR_NAME(seed)] = JsonUtility::ToJson(seed);
    jsonObject[VAR_NAME(backgroundColor)] = JsonUtility::ToJson(graphics.backgroundColor);
    jsonObject[VAR_NAME(ambientColor)] = JsonUtility::ToJson(graphics.ambientColor);
    return JsonUtility::ToFile(path, jsonObject);
}
bool StarSystemScene::FromFile(const char *path) {
    Json::Value jsonObject = JsonUtility::FromFile(path);
    if (jsonObject.isNull())
        return false;
    JsonUtility::FromJson(jsonObject[VAR_NAME(camera)], camera);
    JsonUtility::FromJson(jsonObject[VAR_NAME(cameraController)],
                          cameraController);
    JsonUtility::FromJson(jsonObject[VAR_NAME(sizeLogaritmicScale)],
                          sizeLogaritmicScale);
    JsonUtility::FromJson(jsonObject[VAR_NAME(distanceLogaritmicScale)],
                          distanceLogaritmicScale);
    JsonUtility::FromJson(jsonObject[VAR_NAME(modelOrbitRadiusMultiplier)],
                          modelOrbitRadiusMultiplier);
    JsonUtility::FromJson(jsonObject[VAR_NAME(modelMiniatureSizeRatio)],
                          modelMiniatureSizeRatio);
    JsonUtility::FromJson(jsonObject[VAR_NAME(showOrbitDepth)], showOrbitDepth);
    JsonUtility::FromJson(jsonObject[VAR_NAME(seed)], seed);
    JsonUtility::FromJson(jsonObject[VAR_NAME(backgroundColor)],
                          graphics.backgroundColor);
    JsonUtility::FromJson(jsonObject[VAR_NAME(ambientColor)], graphics.ambientColor);
    return true;
}
#pragma endregion
} // namespace Game