#include "core/json_utility.hpp"
#include "engine/core/debug.hpp"
#include "engine/core/file_system.hpp"
#include "engine/core/input/keybinds.hpp"
// #include "engine/core/input/keyboard_device.hpp"
#include "engine/core/layer_manager.hpp"
#include "engine/core/time.hpp"
#include "engine/core/window.hpp"
#include "engine/defines.hpp"
#include "engine/graphics/light.hpp"
#include "engine/graphics/shader.hpp"
#include "engine/graphics/texture_buffer.hpp"
#include "engine/graphics/texture.hpp"
#include "engine/graphics/types.hpp"
#include "engine/graphics/primitive.hpp"
#include "engine/graphics/mesh_3d.hpp"
#include "engine/graphics/utility.hpp"
#include "engine/graphics/text.hpp"
#include "engine/graphics/postprocessing.hpp"

#include "engine/editor/imgui_utility.hpp"
#include <glad/gl.h>
#include <imgui.h>

#include "star_system_scene.hpp"
#include "game/astros/astro_instance_tree.hpp"
#include "game/generator/generator.hpp"
#include "game/physics/physics.hpp"

#include <GL/gl.h>
// #include <GLFW/glfw3.h>
#include <algorithm>

#define SELECT_PARENT_ASTRO "sel.up"
#define SELECT_CHILD_ASTRO  "sel.down"
#define SELECT_NEXT_SIBLING "sel.right"
#define SELECT_PREV_SIBLING "sel.left"

#define JSON_PATH "json/scenes/star_system_scene.json"

namespace Game {

ADD_LAYER(StarSystemScene)

#pragma region SETUP

void StarSystemScene::Init() {
    FromFile(ResourcesPath(JSON_PATH).c_str());

    Generate();

    debug.info("%s:%s", typeid(StarSystemScene).name(), __FUNCTION__);

    // KEYBINDS
    {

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
    }
    // SHADER
    {

        Shader shaders[2];

        shaders[0].Compile(ResourcesPath("shaders/glsl330/tile_planet.vs").c_str(), GL_VERTEX_SHADER);
        shaders[1].Compile(ResourcesPath("shaders/glsl330/tile_planet.fs").c_str(), GL_FRAGMENT_SHADER);
        _rockyPlanetShader.program.Compile(shaders, 2);
        shaders[0].Free();
        shaders[1].Free();
        _rockyPlanetShader.mvpLoc = _rockyPlanetShader.program.GetUniformLocation(UNIFORM_MVP);
        _rockyPlanetShader.mLoc = _rockyPlanetShader.program.GetUniformLocation(UNIFORM_M);
        _rockyPlanetShader.viewPosLoc = _rockyPlanetShader.program.GetUniformLocation("viewPos");
        _rockyPlanetShader.ambientColorLoc = _rockyPlanetShader.program.GetUniformLocation(UNIFORM_AMBIENT_COLOR);
        _rockyPlanetShader.heightGradientTextureLoc = _rockyPlanetShader.program.GetUniformLocation("heightGradientTexture");
        _rockyPlanetShader.layerHeightCountLoc = _rockyPlanetShader.program.GetUniformLocation("layerHeightCount");
        for (int i = 0; i < _rockyPlanetShader.lightsLocs.size(); ++i)
            PointLight::GetUniformLocations(_rockyPlanetShader.program, i, _rockyPlanetShader.lightsLocs[i]);
        _rockyPlanetShader.lightCountLoc = _rockyPlanetShader.program.GetUniformLocation("lightCount");
        _rockyPlanetShader.program.Use();
        SetUniform(_rockyPlanetShader.heightGradientTextureLoc, 0);
        assert(_rockyPlanetShader.program.Validate());

        shaders[0].Compile(ResourcesPath("shaders/glsl330/system_model_planet.vs").c_str(), GL_VERTEX_SHADER);
        shaders[1].Compile(ResourcesPath("shaders/glsl330/system_model_planet.fs").c_str(), GL_FRAGMENT_SHADER);
        _gasGiantShader.program.Compile(shaders, 2);
        shaders[0].Free();
        shaders[1].Free();
        _gasGiantShader.mvpLoc = _gasGiantShader.program.GetUniformLocation(UNIFORM_MVP);
        _gasGiantShader.mLoc = _gasGiantShader.program.GetUniformLocation(UNIFORM_M);
        _gasGiantShader.viewPosLoc = _gasGiantShader.program.GetUniformLocation("viewPos");
        _gasGiantShader.ambientColorLoc = _gasGiantShader.program.GetUniformLocation(UNIFORM_AMBIENT_COLOR);
        Material::GetUniformLocations(_gasGiantShader.program, _gasGiantShader.materialLocs);
        _gasGiantShader.heightTextureLoc = _gasGiantShader.program.GetUniformLocation("heightTexture");
        for (int i = 0; i < _gasGiantShader.lightsLocs.size(); ++i)
            PointLight::GetUniformLocations(_gasGiantShader.program, i, _gasGiantShader.lightsLocs[i]);
        _gasGiantShader.lightCountLoc = _gasGiantShader.program.GetUniformLocation("lightCount");
        _gasGiantShader.heightScaleLoc = _gasGiantShader.program.GetUniformLocation("heightScale");
        _gasGiantShader.program.Use();
        graphics.ambientColor.SetUniformRGB(_gasGiantShader.ambientColorLoc);
        SetUniform(_gasGiantShader.materialLocs[0], 0);
        SetUniform(_gasGiantShader.materialLocs[1], 1);
        SetUniform(_gasGiantShader.materialLocs[2], 2);
        SetUniform(_gasGiantShader.heightTextureLoc, 3);
        assert(_gasGiantShader.program.Validate());

        shaders[0].Compile(ResourcesPath("shaders/glsl330/star.vs").c_str(), GL_VERTEX_SHADER);
        shaders[1].Compile(ResourcesPath("shaders/glsl330/star.fs").c_str(), GL_FRAGMENT_SHADER);
        _starShader.program.Compile(shaders, 2);
        shaders[0].Free();
        shaders[1].Free();
        _starShader.transformLoc = _starShader.program.GetUniformLocation(UNIFORM_TRANSFORM);
        _starShader.colorLoc = _starShader.program.GetUniformLocation(UNIFORM_COLOR);
        _starShader.program.Use();
        SetUniform(_starShader.program.GetUniformLocation("colorGradient"), 0);
        SetUniform(_starShader.program.GetUniformLocation("heightMap"), 1);
        assert(_starShader.program.Validate());

        shaders[0].Compile(ResourcesPath("shaders/glsl330/skybox.vs").c_str(), GL_VERTEX_SHADER);
        shaders[1].Compile(ResourcesPath("shaders/glsl330/skybox.fs").c_str(), GL_FRAGMENT_SHADER);
        _skyboxShader.program.Compile(shaders, 2);
        shaders[0].Free();
        shaders[1].Free();
        _skyboxShader.transformLoc = _skyboxShader.program.GetUniformLocation(UNIFORM_TRANSFORM);
        _skyboxShader.program.Use();
        SetUniform(_skyboxShader.program.GetUniformLocation("skybox"), 0);
        assert(_skyboxShader.program.Validate());

        ShaderProgram::Unuse();
    }
    // MESHES
    {
        // graphics.sphere.Init(Mesh3D::CubeMap({}, 2.0f));
        // graphics.sphere.Init(Mesh3D::Sphere({}, 1.0f, 24, 32));
        graphics.sphere.Init(Mesh3D::SphereCubemap({}, 1.0f, 12));
        graphics.flatCube.Init(Mesh3D::CubeFlat({}, vec3(1.0f)));
    }
    // TEXTURES
    {
        int texIdx = 0;
        std::array<Texture, TEXTURE_CUBEMAP_FACE_COUNT> skyboxTextures;
        skyboxTextures[texIdx++].FromFile(ResourcesPath("images/skybox/space_right.png").c_str());
        skyboxTextures[texIdx++].FromFile(ResourcesPath("images/skybox/space_left.png").c_str());
        skyboxTextures[texIdx++].FromFile(ResourcesPath("images/skybox/space_top.png").c_str());
        skyboxTextures[texIdx++].FromFile(ResourcesPath("images/skybox/space_bot.png").c_str());
        skyboxTextures[texIdx++].FromFile(ResourcesPath("images/skybox/space_front.png").c_str());
        skyboxTextures[texIdx++].FromFile(ResourcesPath("images/skybox/space_back.png").c_str());
        // std::array<const void *, TEXTURE_CUBEMAP_FACE_COUNT> skyboxTextureRawData;
        const void *skyboxTextureRawData[TEXTURE_CUBEMAP_FACE_COUNT];
        for (int i = 0; i < TEXTURE_CUBEMAP_FACE_COUNT; ++i)
            skyboxTextureRawData[i] = skyboxTextures[i].data.data();
        const ivec2 faceSize = skyboxTextures[0].size;
        assert(faceSize.x >= 0 && faceSize.x <= GL_MAX_TEXTURE_SIZE);
        assert(faceSize.y >= 0 && faceSize.y <= GL_MAX_TEXTURE_SIZE);
        for (int i = 1; i < TEXTURE_CUBEMAP_FACE_COUNT; ++i)
            assert(skyboxTextures[i].size == faceSize);
        graphics.skyboxCubemap.InitCubemap(skyboxTextures[0].size, skyboxTextureRawData, skyboxTextures[0].channels);

        graphics.DEBUG_texture.Init(skyboxTextures[0]);
    }
    graphics.backgroundColor.SetClearColor();
    // DEFAULT CAMERA
    postprocessing.SetCameraFar(camera.far);
    postprocessing.SetCameraNear(camera.near);
    // camera.fovy = 45;
    // camera.position = {0, 10, -50};
    // camera.up = {0, 1, 0};

    // FocusAstro(mainAstro);
}

void StarSystemScene::Free() {

    keybinds.RemoveKeyAction(SELECT_PARENT_ASTRO);
    keybinds.RemoveKeyAction(SELECT_CHILD_ASTRO);
    keybinds.RemoveKeyAction(SELECT_NEXT_SIBLING);
    keybinds.RemoveKeyAction(SELECT_PREV_SIBLING);

    _gasGiantShader.program.Free();
    _starShader.program.Free();
    _skyboxShader.program.Free();
    graphics.sphere.Free();
    graphics.flatCube.Free();

    Clear();
    ToFile(ResourcesPath(JSON_PATH).c_str());
#if DEBUG_MODE
    JsonUtility::ToFile(TestResourcesPath(
                            "json/star_system_scene_astoData.json")
                            .c_str(),
                        astroData.ToJson());
#endif
}
#pragma endregion

#pragma region UPDATE

void StarSystemScene::Update() {
    // debug.info("%s:%s", typeid(StarSystemScene).name(), __FUNCTION__);

    SelectFocusAstro();
    // orbitCamera.Update();
    firstPersonCamera.Update();
    vec3 currentFocusedPos;
    if (focusedAstro != nullptr)
        currentFocusedPos = focusedAstro->instance.position;
    if (astroInstanceTrees.size() > 0) {
        astroInstanceTrees[0].UpdateOrbitPosition(showOrbitDepth, physics.time, vec3_zero);
        UpdateAstroModelTransforms();
    }
    if (focusedAstro != nullptr)
        focusedAstroMovement = focusedAstro->instance.position - currentFocusedPos;
    // UpdateCameraOrbit();
    // UpdateLights();
}
#pragma endregion

#pragma region DRAW

void StarSystemScene::Draw() {

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    // glClear(GL_DEPTH_BUFFER_BIT);
    // glClear(GL_COLOR_BUFFER_BIT);
    // postprocessing.StartFrameBuffer();

    // glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    // glEnable(GL_BLEND); // Does not work with G-BUFFER!!!

    // glEnable(GL_CULL_FACE);
    // glCullFace(GL_BACK);
    // glFrontFace(GL_CCW);
    // glCullFace(GL_FRONT);
    // glFrontFace(GL_CW);

    const mat4 proj = camera.PerspectiveProjection();
    // const mat4 proj = camera.OrthogonalProjection();
    const mat4 view = camera.View();
    const mat4 vp = proj * view;
    primitive.SetViewProjection(vp);

    {
        // set light shaders
        _gasGiantShader.program.Use();
        graphics.ambientColor.SetUniformRGB(_gasGiantShader.ambientColorLoc);
        SetLightsUniforms(_gasGiantShader.lightsLocs, _gasGiantShader.lightCountLoc);
        SetUniform(_gasGiantShader.viewPosLoc, camera.position);
        SetUniform(_gasGiantShader.heightScaleLoc, graphics.astroHeightScale);

        _rockyPlanetShader.program.Use();
        graphics.ambientColor.SetUniformRGB(_rockyPlanetShader.ambientColorLoc);
        SetLightsUniforms(_rockyPlanetShader.lightsLocs, _rockyPlanetShader.lightCountLoc);
        SetUniform(_rockyPlanetShader.viewPosLoc, camera.position);
    }

    DrawAstros(vp);
    DrawSkybox(proj, view);

    // postprocessing.Draw();

    text.DrawFPS({0, window.GetHeight() - 20}, 10);
    text.Draw(VAR_NAME(StarSystemScene), {0, window.GetHeight() - 10}, 10.0f, Color32::white);

    {
        // Draw orbits
        const uint32_t primitiveDrawMode = primitive.GetDrawMode();
        primitive.SetDrawMode(GL_LINE_LOOP);
        for (int i = 0; i < astroInstanceTrees.size(); ++i) {
            if (astroInstanceTrees[i].GetLevel() >= showOrbitDepth)
                continue;
            astroInstanceTrees[i].DrawChildrenOrbitLines();
        }
        primitive.SetDrawMode(primitiveDrawMode);
    }

    {
        // DEBUG
        if (focusedAstro != nullptr) {

            // primitive.DrawQuad({256 / 2, 128 / 2}, {256, 128}, 0, focusedAstro->instance.GetMaterial().diffuseTexture);
            // primitive.DrawQuad({256 + 256 / 2, 128 / 2}, {256, 128}, 0, focusedAstro->instance.GetHeightTexture());
        }

        primitive.DrawQuad({256 / 2, 128 + 128 / 2}, {256, 128}, 0, graphics.DEBUG_texture);

        // primitive.DrawSphere({}, 20, Color32::red);
        // primitive.DrawCube({0, 0, 30}, {10, 10, 10}, Color32::yellow);

        primitive.DrawGrid(camera.position, 1, 1000, Color32::white, Color32::grey);
        const vec2 axisSize{50, 5};
        primitive.DrawWorldAxis(view, vec2{axisSize.x}, axisSize.x, axisSize.y);
    }
}
#pragma endregion

#pragma region EDITOR GUI

EDITOR_GUI_IMPL(StarSystemScene, {
{
   EDITOR_GUI_JSON
} // namespace Game
{
    Json::Value jsonValue = JsonUtility::ToJson(astroData);
    ImguiUtility::Edit("AstroData", jsonValue);
    JsonUtility::FromJson(jsonValue, astroData);
} // namespace Game
})
#pragma endregion

#pragma region UTILITY
void StarSystemScene::DrawAstros(const mat4 &vp) const {
    DrawRockyPlanetAstros(vp);
    DrawGasGiantAstros(vp);
    DrawStarAstros(vp);
}
void StarSystemScene::DrawRockyPlanetAstros(const mat4 &vp) const {
    _rockyPlanetShader.program.Use();
    // graphics.ambientColor.SetUniformRGB(_astroShader.ambientColorLoc);
    // SetLightsUniforms();
    SetUniform(_rockyPlanetShader.viewPosLoc, camera.position);
    // SetUniform(_astroShader.heightScaleLoc, graphics.astroHeightScale);

    for (int i = 0; i < astroInstanceTrees.size(); ++i) {
        if (astroInstanceTrees[i].GetLevel() > showOrbitDepth)
            continue;
        const AstroInstance &astroInstance = astroInstanceTrees[i].instance;
        if (astroInstance.data.type != AstroType::ROCKY_PLANET)
            continue;
        const mat4 m = astroInstance.GetModelTransform();
        const mat4 mvp = vp * m;
        SetUniform(_rockyPlanetShader.mvpLoc, mvp);
        SetUniform(_rockyPlanetShader.mLoc, m);
        SetUniform(_rockyPlanetShader.layerHeightCountLoc, astroInstance.GetMaxLayerCount());
        astroInstance.heightTexture.Bind(0);
        astroInstance.BindTileMesh();
        astroInstance.DrawTileMesh();
    }
}
void StarSystemScene::DrawGasGiantAstros(const mat4 &vp) const {
    graphics.sphere.Bind();
    _gasGiantShader.program.Use();
    // graphics.ambientColor.SetUniformRGB(_astroShader.ambientColorLoc);
    // SetLightsUniforms();
    // SetUniform(_astroShader.viewPosLoc, camera.position);
    // SetUniform(_astroShader.heightScaleLoc, graphics.astroHeightScale);

    for (int i = 0; i < astroInstanceTrees.size(); ++i) {
        if (astroInstanceTrees[i].GetLevel() > showOrbitDepth)
            continue;
        const AstroInstance &astroInstance = astroInstanceTrees[i].instance;
        if (astroInstance.data.type != AstroType::GAS_GIANT)
            continue;
        const mat4 m = astroInstance.GetModelTransform();
        const mat4 mvp = vp * m;
        SetUniform(_gasGiantShader.mvpLoc, mvp);
        SetUniform(_gasGiantShader.mLoc, m);
        astroInstance.material.SetUniforms(_gasGiantShader.materialLocs);
        astroInstance.heightTexture.Bind(3);
        graphics.sphere.Draw();
    }
}
void StarSystemScene::DrawStarAstros(const mat4 &vp) const {
    _starShader.program.Use();
    graphics.sphere.Bind();
    for (int i = 0; i < astroInstanceTrees.size(); ++i) {
        if (astroInstanceTrees[i].GetLevel() > showOrbitDepth)
            continue;
        const AstroInstance &astroInstance = astroInstanceTrees[i].instance;
        if (astroInstance.data.type != AstroType::STAR)
            continue;

        const mat4 mvp = vp * astroInstance.GetModelTransform();
        SetUniform(_starShader.transformLoc, mvp);
        astroInstance.light.diffuse.SetUniformRGB(_starShader.colorLoc);
        astroInstance.material.diffuseTexture.Bind(0);
        astroInstance.heightTexture.Bind(1);
        graphics.sphere.Draw();
    }
}

void StarSystemScene::DrawSkybox(const mat4 &proj, const mat4 &view) const {
    glDisable(GL_CULL_FACE);
    glFrontFace(GL_CW);
    glDepthMask(GL_FALSE);
    glDepthFunc(GL_LEQUAL);
    const mat4 transform = proj * mat4(mat3(view));
    _skyboxShader.program.Use();
    SetUniform(_skyboxShader.transformLoc, transform);
    graphics.skyboxCubemap.Bind(0);
    graphics.flatCube.Bind();
    graphics.flatCube.Draw();
    glFrontFace(GL_CCW);
    glDepthMask(GL_TRUE);
    glDepthFunc(GL_LESS);
    glEnable(GL_CULL_FACE);
}

// void StarSystemScene::CreateLights() {
//     lights.clear();
//     lightSourceAstroIndices.clear();

//     for (int i = 0; i < astroInstances.size(); ++i) {
//         if (astroInstances[i]->data.type != AstroType::STAR)
//             continue;
//         PointLight l; // TODO
//         l.position = astroInstances[i]->position;
//         l.diffuse = l.specular = Color{Color32::white} * 5.0f;
//         l.attenuation = {};
//         lights.emplace_back(l);
//         lightSourceAstroIndices.push_back(i);
//     }
// }
// update on shader
// void StarSystemScene::UpdateLights() {
//     assert(lights.size() == lightSourceAstroIndices.size());
//     // const mat4 &view = camera.View();
//     for (int i = 0; i < lights.size(); ++i) {
//         const uint32_t astroIdx = lightSourceAstroIndices[i];
//         // lights[i].position = view * vec4{astroInstances[astroIdx].position, 1};
//         lights[i].position = astroInstances[astroIdx]->position;
//     }
// }
void StarSystemScene::SetLightsUniforms(const ShaderLightLocsArray &lightLocsArray, const int lightCountLoc) const {
    int lightSourceCount = 0;
    for (size_t i = 0; i < astroInstanceTrees.size(); ++i) {
        const AstroInstance &astroInstance = astroInstanceTrees[i].instance;
        if (astroInstance.data.type != AstroType::STAR)
            continue;
        astroInstance.light.SetUniforms(lightLocsArray[lightSourceCount]);
        lightSourceCount++;
    }
    SetUniform(lightCountLoc, lightSourceCount);
}
void StarSystemScene::UpdateCameraOrbit() {
    if (focusedAstro == nullptr)
        return;
    camera.target += focusedAstroMovement;
    camera.position += focusedAstroMovement;
}
void StarSystemScene::SelectFocusAstro() {
    const AstroInstanceTree *currentFocusedAstro = focusedAstro;
    const AstroInstanceTree *mainAstro = &(astroInstanceTrees[0]);

    if (keybinds.IsKeyTriggered(SELECT_PARENT_ASTRO)) {
        if (currentFocusedAstro == nullptr) {
            currentFocusedAstro = mainAstro;
        } else {
            currentFocusedAstro = currentFocusedAstro->parent
                                      ? currentFocusedAstro->parent
                                      : currentFocusedAstro;
        }
    }
    if (keybinds.IsKeyTriggered(SELECT_CHILD_ASTRO)) {
        if (currentFocusedAstro == nullptr) {
            currentFocusedAstro = mainAstro;
        } else {
            currentFocusedAstro = currentFocusedAstro->children.empty()
                                      ? currentFocusedAstro
                                      : currentFocusedAstro->children.front();
        }
    }
    if (keybinds.IsKeyTriggered(SELECT_NEXT_SIBLING)) {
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
    if (keybinds.IsKeyTriggered(SELECT_PREV_SIBLING)) {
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
void StarSystemScene::FocusAstro(const AstroInstanceTree *systemModelAstro) {
    prevFocusedAstro = focusedAstro;
    focusedAstro = systemModelAstro;
    if (focusedAstro == nullptr)
        return;
    vec3 astroPos = systemModelAstro->instance.position;
    vec3 direction = glm::normalize(astroPos);
    if (focusedAstro->parent == nullptr)
        direction = {0, 0, 1};
    float dist = systemModelAstro->instance.data.radius * 2;
    vec3 pos = astroPos + direction * dist;
    camera.position = pos;
    camera.target = astroPos;
}
void StarSystemScene::UpdateAstroModelTransforms() {
    for (int i = 0; i < astroInstanceTrees.size(); ++i) {
        AstroInstanceTree &astro = astroInstanceTrees[i];
        if (astro.GetLevel() > showOrbitDepth)
            continue;
        // astroModelTransforms[i] = astro.instance.GetModelTransform();
        astro.instance.ComputeModelTransform();
    }
}

#pragma endregion

#pragma region GENERATION
void StarSystemScene::Generate() {
    // load AstroData
    float mass = generator.config.mainAstroMassRange.GetRandomValue();
    astroData = AstroData::Generate(mass, generator.config.maxRecursionDepth);
    int astroCount = astroData.GetTreeAstroCount();
    // astroInstances.reserve(astroCount);
    astroInstanceTrees.reserve(astroCount);
    // astroModelTransforms.resize(astroCount);
    // assert(astroCount == 0);
    GenerateAstroTree(astroData);
    assert(astroCount == astroInstanceTrees.size());
    astroInstanceTrees[0].SetTreeLevelRecursive(1);

    // CreateLights();
}
AstroInstanceTree &StarSystemScene::GenerateAstroTree(const AstroData &data) {

    AstroInstanceTree &astroInstanceTree = astroInstanceTrees.emplace_back(data);
    // SetAstroInstance(astroInstanceTree.instance);
    astroInstanceTree.instance.Generate();

    // AstroInstanceTree &systemModel = astoInstanceTrees.back();
    astroInstanceTree.SetModelOrbitRadius(data.orbitRadius);
    for (int i = 0; i < data.children.size(); ++i) {
        AstroInstanceTree &astroInstanceTreeChild = GenerateAstroTree(data.children[i]);
        // childModel->SetModelOrbitRadius(data.radius + data.children[i].radius);
        astroInstanceTree.AddChild(astroInstanceTreeChild);
    }
    return astroInstanceTree;
}

// void StarSystemScene::SetAstroInstance(AstroInstance &instance) {
//     switch (instance.data.type) {
//     case AstroType::ROCKY_PLANET: {

//         // instance.shaderProgram = _astroShader.program;
//         int tileCount = generator.GetClosestAvailableTileNumberFromRadius(instance.data.radius);
//         const Generator::PlanetData &planetData = generator.UsePlanetData(tileCount);
//         instance.meshBuffer = planetData.meshBuffer;
//     }

//     break;
//     case AstroType::GAS_GIANT:
//         // instance.shaderProgram = _astroShader.program;
//         break;
//     case AstroType::STAR:
//         // instance.shaderProgram = _starShader.program;
//         break;
//     default:
//         break;
//     }
// }

void StarSystemScene::Clear() {
    astroInstanceTrees.clear();
    focusedAstro = nullptr;
}
// void StarSystemScene::DrawAstroTree(const AstroInstanceTree &astroModel) const
// {}
#pragma endregion

#pragma region FILE IO
Json::Value StarSystemScene::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(camera)] = JsonUtility::ToJson(camera);
    jsonObject[VAR_NAME(orbitCamera)] =
        JsonUtility::ToJson(orbitCamera);
    jsonObject[VAR_NAME(firstPersonCamera)] =
        JsonUtility::ToJson(firstPersonCamera);
    jsonObject[VAR_NAME(sizeLogaritmicScale)] =
        JsonUtility::ToJson(sizeLogaritmicScale);
    jsonObject[VAR_NAME(distanceLogaritmicScale)] =
        JsonUtility::ToJson(distanceLogaritmicScale);
    jsonObject[VAR_NAME(modelOrbitRadiusMultiplier)] =
        JsonUtility::ToJson(modelOrbitRadiusMultiplier);
    jsonObject[VAR_NAME(modelMiniatureSizeRatio)] =
        JsonUtility::ToJson(modelMiniatureSizeRatio);
    jsonObject[VAR_NAME(showOrbitDepth)] = JsonUtility::ToJson((int)showOrbitDepth);
    jsonObject[VAR_NAME(seed)] = JsonUtility::ToJson(seed);
    jsonObject[VAR_NAME(backgroundColor)] = JsonUtility::ToJson(graphics.backgroundColor);
    jsonObject[VAR_NAME(ambientColor)] = JsonUtility::ToJson(graphics.ambientColor);
    jsonObject[VAR_NAME(astroHeightScale)] = JsonUtility::ToJson(graphics.astroHeightScale);

    return jsonObject;
}
void StarSystemScene::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(camera)], camera);
    JsonUtility::FromJson(jsonObject[VAR_NAME(orbitCamera)],
                          orbitCamera);
    JsonUtility::FromJson(jsonObject[VAR_NAME(firstPersonCamera)],
                          firstPersonCamera);
    JsonUtility::FromJson(jsonObject[VAR_NAME(sizeLogaritmicScale)],
                          sizeLogaritmicScale);
    JsonUtility::FromJson(jsonObject[VAR_NAME(distanceLogaritmicScale)],
                          distanceLogaritmicScale);
    JsonUtility::FromJson(jsonObject[VAR_NAME(modelOrbitRadiusMultiplier)],
                          modelOrbitRadiusMultiplier);
    JsonUtility::FromJson(jsonObject[VAR_NAME(modelMiniatureSizeRatio)],
                          modelMiniatureSizeRatio);
    JsonUtility::FromJson(jsonObject[VAR_NAME(showOrbitDepth)], (int &)showOrbitDepth);
    JsonUtility::FromJson(jsonObject[VAR_NAME(seed)], seed);
    JsonUtility::FromJson(jsonObject[VAR_NAME(backgroundColor)],
                          graphics.backgroundColor);
    JsonUtility::FromJson(jsonObject[VAR_NAME(ambientColor)], graphics.ambientColor);
    JsonUtility::FromJson(jsonObject[VAR_NAME(astroHeightScale)], graphics.astroHeightScale);
}
bool StarSystemScene::ToFile(const char *path) const {
    Json::Value jsonObject = ToJson();
    return JsonUtility::ToFile(path, jsonObject);
}
bool StarSystemScene::FromFile(const char *path) {
    Json::Value jsonObject = JsonUtility::FromFile(path);
    if (jsonObject.isNull())
        return false;
    FromJson(jsonObject);
    return true;
}
#pragma endregion
} // namespace Game