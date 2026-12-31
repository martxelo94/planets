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
#include "engine/editor/utility.hpp"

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
        SetupKeybinds();
    }
    // SHADER
    {
        _rockyPlanetMaterial.Init();
        _gasGiantMaterial.Init();
        _starMaterial.Init();
    }
    // MESHES
    {
        graphics.sphere.Init(Mesh3D::SphereCubemap({}, 1.0f, 12));
    }
    // BUFFERS
    {
        graphics.cameraUniformBuffer.Init(sizeof(graphics.cameraMatrices));
        graphics.cameraUniformBuffer.Bind(UNIFORM_BLOCK_BINDING_CAMERA_MATRICES);

        graphics.pointLightsUniformBuffer.Init(sizeof(PointLightsUniformBlock));
        graphics.pointLightsUniformBuffer.Bind(UNIFORM_BLOCK_BINDING_POINT_LIGHTS);
    }

    skybox.Init({"images/skybox/space_right.png",
                 "images/skybox/space_left.png",
                 "images/skybox/space_top.png",
                 "images/skybox/space_bot.png",
                 "images/skybox/space_front.png",
                 "images/skybox/space_back.png"});

    graphics.backgroundColor.SetClearColor();
    // DEFAULT CAMERA
    postprocessing.SetCameraFarUniforms(camera.far);
    postprocessing.SetCameraNearUniforms(camera.near);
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

    skybox.Free();

    _rockyPlanetMaterial.Free();
    _gasGiantMaterial.Free();
    _starMaterial.Free();

    graphics.cameraUniformBuffer.Free();
    graphics.pointLightsUniformBuffer.Free();
    graphics.sphere.Free();

    Clear();
    ToFile(ResourcesPath(JSON_PATH).c_str());
#if DEBUG_MODE
    if (saveAstroData) {
        JsonUtility::ToFile(TestResourcesPath(
                                "json/star_system_scene_astoData.json")
                                .c_str(),
                            astroDataTree.ToJson());
    }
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
}
#pragma endregion

#pragma region DRAW

void StarSystemScene::Draw() {

    // glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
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

    graphics.cameraMatrices[0] = camera.PerspectiveProjection();
    graphics.cameraMatrices[1] = camera.View();
    graphics.cameraMatrices[2] = graphics.cameraMatrices[0] * graphics.cameraMatrices[1];
    const mat4 &proj = graphics.cameraMatrices[0];
    const mat4 &view = graphics.cameraMatrices[1];
    const mat4 &vp = graphics.cameraMatrices[2];
    graphics.cameraUniformBuffer.Set(graphics.cameraMatrices, sizeof(graphics.cameraMatrices), 0);
    SetLightsUniforms();

    primitive.SetViewProjection(vp);

    DrawRockyPlanetAstros();
    DrawGasGiantAstros();
    DrawStarAstros(vp);

    skybox.Draw(proj, view);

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

        if (graphics.DEBUG_texture.IsValid())
            primitive.DrawQuad({256 / 2, 128 + 128 / 2}, {256, 128}, 0, graphics.DEBUG_texture);

        // primitive.DrawSphere({}, 20, Color32::red);
        // primitive.DrawCube({0, 0, 30}, {10, 10, 10}, Color32::yellow);

        Editor::DrawEditorSceneElements(camera.position, view, VAR_NAME(StarSystemScene));
    }
}
#pragma endregion

#pragma region DRAWING UTILITY

void StarSystemScene::DrawRockyPlanetAstros() const {
    _rockyPlanetMaterial.program.Use();
    graphics.ambientColor.SetUniformRGB(_rockyPlanetMaterial.ambientColorLoc);
    // SetLightsUniforms(_rockyPlanetMaterial.lightsLocs, _rockyPlanetMaterial.lightCountLoc);
    SetUniform(_rockyPlanetMaterial.viewPosLoc, camera.position);

    for (int i = 0; i < astroInstanceTrees.size(); ++i) {
        if (astroInstanceTrees[i].GetLevel() > showOrbitDepth)
            continue;
        const AstroInstance &astroInstance = astroInstanceTrees[i].instance;
        if (AstroType::ROCKY_PLANET != astroInstance.data.type)
            continue;
        astroInstance.DrawRockyPlanet(_rockyPlanetMaterial);
    }
}
void StarSystemScene::DrawGasGiantAstros() const {
    _gasGiantMaterial.program.Use();
    graphics.ambientColor.SetUniformRGB(_gasGiantMaterial.ambientColorLoc);
    SetUniform(_gasGiantMaterial.viewPosLoc, camera.position);
    SetUniform(_gasGiantMaterial.heightScaleLoc, graphics.astroHeightScale);

    graphics.sphere.Bind();

    for (int i = 0; i < astroInstanceTrees.size(); ++i) {
        if (astroInstanceTrees[i].GetLevel() > showOrbitDepth)
            continue;
        const AstroInstance &astroInstance = astroInstanceTrees[i].instance;
        if (AstroType::GAS_GIANT != astroInstance.data.type)
            continue;
        astroInstance.SetUntiledShadedAstroUniforms(_gasGiantMaterial);
        graphics.sphere.Draw();
    }
}
void StarSystemScene::DrawStarAstros(const mat4 &vp) const {

    _starMaterial.program.Use();
    graphics.sphere.Bind();

    for (int i = 0; i < astroInstanceTrees.size(); ++i) {
        if (astroInstanceTrees[i].GetLevel() > showOrbitDepth)
            continue;
        const AstroInstance &astroInstance = astroInstanceTrees[i].instance;
        if (AstroType::STAR != astroInstance.data.type)
            continue;
        astroInstance.SetGlowingAstroUniforms(_starMaterial, vp);
        graphics.sphere.Draw();
    }
}

void StarSystemScene::SetLightsUniforms() const {
    PointLightsUniformBlock pointLights;
    pointLights.count = 0;
    for (size_t i = 0; i < astroInstanceTrees.size(); ++i) {
        const AstroInstance &astroInstance = astroInstanceTrees[i].instance;
        if (astroInstance.data.type != AstroType::STAR)
            continue;
        pointLights.lights[pointLights.count++] = astroInstance.light;
    }
    graphics.pointLightsUniformBuffer.Set(&pointLights, sizeof(pointLights), 0);
}

#pragma endregion

#pragma region LOGIC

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
        astro.instance.UpdateRotation();
        astro.instance.ComputeModelTransform();
    }
}

void StarSystemScene::SetupKeybinds() const {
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
#pragma endregion

#pragma region GENERATION
void StarSystemScene::Generate() {
    // load AstroData
    float mass = generator.config.mainAstroMassRange.GetRandomValue();
    astroDataTree = AstroDataTree::Generate(mass, generator.config.maxRecursionDepth);
    int astroCount = astroDataTree.GetTreeAstroCount();
    astroInstanceTrees.reserve(astroCount);
    CreateAstroTree(astroDataTree);
    astroInstanceTrees[0].UpdateOrbitPosition(-1, 0, vec3_zero);
    for (AstroInstanceTree &tree : astroInstanceTrees)
        tree.instance.Generate();
    assert(astroInstanceTrees.size() == astroCount);
    astroInstanceTrees[0].SetTreeLevelRecursive(1);
}
AstroInstanceTree &StarSystemScene::CreateAstroTree(const AstroDataTree &dataTree) {

    AstroInstanceTree &astroInstanceTree = astroInstanceTrees.emplace_back(dataTree);
    astroInstanceTree.SetModelOrbitRadius(dataTree.data.orbitRadius);
    for (int i = 0; i < dataTree.children.size(); ++i) {
        AstroInstanceTree &astroInstanceTreeChild = CreateAstroTree(dataTree.children[i]);
        astroInstanceTree.AddChild(astroInstanceTreeChild);
    }
    return astroInstanceTree;
}

void StarSystemScene::Clear() {
    astroInstanceTrees.clear();
    focusedAstro = nullptr;
}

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
    jsonObject[VAR_NAME(saveAstroData)] = JsonUtility::ToJson(saveAstroData);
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
    JsonUtility::FromJson(jsonObject[VAR_NAME(saveAstroData)], saveAstroData);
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

#pragma region EDITOR
#if DEBUG_MODE
void StarSystemScene::Edit() {
    {
        IMGUI_UTILITY_EDIT_JSON("Json")
    }
    {
        Json::Value jsonObject = astroDataTree.ToJson();
        if (Editor::Gui::Edit("Astro Data Tree", jsonObject))
            astroDataTree.FromJson(jsonObject);
    }
    if (astroInstanceTrees.empty())
        return;
    if (ImGui::CollapsingHeader("AstroInstanceTrees"))
        astroInstanceTrees[0].Edit();
}
#endif
#pragma endregion

} // namespace Game