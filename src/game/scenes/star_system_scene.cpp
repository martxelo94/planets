#include "star_system_scene.hpp"
#include "assets/asset_library.hpp"
#include "game/generator/generator.hpp"
#include "engine/core/input/keybinds.hpp"
#include "engine/core/input/keyboard_device.hpp"
#include "engine/core/time.hpp"
#include "engine/core/log.hpp"
#include <algorithm>

#define SELECT_PARENT_ASTRO "sel.up"
#define SELECT_CHILD_ASTRO "sel.down"
#define SELECT_NEXT_SIBLING "sel.right"
#define SELECT_PREV_SIBLING "sel.left"

namespace Game {

#pragma region SCENE
void StarSystemScene::Initialize() {

  // KEYBINDS
  if (!keybinds.HasAction(SELECT_PARENT_ASTRO)) {
    keybinds.AddKeyCombination(
        SELECT_PARENT_ASTRO,
        {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_LEFT_CONTROL},
         {Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_UP}});
    keybinds.AddKeyCombination(SELECT_PARENT_ASTRO,
                               {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_I}});
  }
  if (!keybinds.HasAction(SELECT_CHILD_ASTRO)) {
    keybinds.AddKeyCombination(
        SELECT_CHILD_ASTRO,
        {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_LEFT_CONTROL},
         {Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_DOWN}});
    keybinds.AddKeyCombination(SELECT_CHILD_ASTRO,
                               {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_K}});
  }
  if (!keybinds.HasAction(SELECT_NEXT_SIBLING)) {
    keybinds.AddKeyCombination(
        SELECT_NEXT_SIBLING,
        {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_LEFT_CONTROL},
         {Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_RIGHT}});
    keybinds.AddKeyCombination(SELECT_NEXT_SIBLING,
                               {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_L}});
  }
  if (!keybinds.HasAction(SELECT_PREV_SIBLING)) {
    keybinds.AddKeyCombination(
        SELECT_PREV_SIBLING,
        {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_LEFT_CONTROL},
         {Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_LEFT}});
    keybinds.AddKeyCombination(SELECT_PREV_SIBLING,
                               {{Keybinds::InputDeviceType::KEYBOARD, GLFW_KEY_J}});
  }

  // SHADER
  {
    lightingShader = LoadShader(RESOURCES_PATH "shaders/glsl330/lighting.vs",
                                RESOURCES_PATH "shaders/glsl330/lighting.fs");
    lightingShader.locs[SHADER_LOC_VECTOR_VIEW] =
        GetShaderLocation(lightingShader, "viewPos");
    int ambientLoc = GetShaderLocation(lightingShader, "ambient");
    float ambientRGBA[4] = {(float)ambientColor.r, (float)ambientColor.g,
                            (float)ambientColor.b, (float)ambientColor.a};
    SetShaderValue(lightingShader, ambientLoc, ambientRGBA,
                   SHADER_UNIFORM_VEC4);
  }
  // DEFAULT CAMERA
  camera.fovy = 45;
  camera.position = {0, 10, -10};
  camera.up = {0, 1, 0};

  FromFile(jsonPath.c_str());

  Generate();
  FocusAstro(mainAstro);
}

void StarSystemScene::Free() {

  keybinds.RemoveKeyAction(SELECT_PARENT_ASTRO);
  keybinds.RemoveKeyAction(SELECT_CHILD_ASTRO);
  keybinds.RemoveKeyAction(SELECT_NEXT_SIBLING);
  keybinds.RemoveKeyAction(SELECT_PREV_SIBLING);

  UnloadShader(lightingShader);

  Clear();
  ToFile(jsonPath.c_str());
#if DEBUG_MODE
  JsonUtility::ToFile(RESOURCES_TESTS_PATH
                      "json/star_system_scene_astoData.json",
                      astroData.ToJson());
#endif
}

void StarSystemScene::Update() {
  SelectFocusAstro();
  cameraController.Update();
  vec3 currentFocusedPos;
  if (focusedAstro != nullptr)
    currentFocusedPos = focusedAstro->instance.position;
  if (mainAstro != nullptr) {
    mainAstro->UpdateOrbitPosition(showOrbitDepth, Engine::time.time, vec3_zero);
  }
  if (focusedAstro != nullptr)
    focusedAstroMovement = focusedAstro->instance.position - currentFocusedPos;
  UpdateCameraOrbit();

  UpdateLights();
  // update shader camera values
  SetShaderValue(lightingShader, lightingShader.locs[SHADER_LOC_VECTOR_VIEW],
                 (float *)&camera.position, SHADER_UNIFORM_VEC3);
}

void StarSystemScene::Draw() {
  ClearBackground(backgroundColor);
  BeginMode3D(camera);
  {
    if (mainAstro != nullptr) {
      BeginShaderMode(lightingShader);
      mainAstro->Draw(showOrbitDepth);
      EndShaderMode();
      mainAstro->DrawOrbitLine(showOrbitDepth);
    }
    // DrawAstroTree(*mainAstro);
    DrawGrid(100, 1);
  }
  EndMode3D();
}

void StarSystemScene::DrawGui(const Rectangle &rect) {
  // TODO: implement me
}
#pragma endregion

#pragma region UTILITY
void StarSystemScene::CreateLights(const SystemModelAstro &astro) {
  if (astro.instance.data.type == AstroType::STAR) {
    Light l = CreateLight(LIGHT_POINT, vec3Zero(), vec3Zero(), WHITE,
                          lightingShader);
    lights.push_back(l);
    lightSourceAstros.push_back(&astro.instance);
  }
  for (int i = 0; i < astro.children.size(); ++i)
    CreateLights(*astro.children[i]);
}
// update on shader
void StarSystemScene::UpdateLights() {
  assert(lights.size() == lightSourceAstros.size());
  for (int i = 0; i < lights.size(); ++i) {
    lights[i].position = lightSourceAstros[i]->position;
    // UpdateLightValues(lightingShader, lights[i]);
    SetShaderValue(lightingShader, lights[i].positionLoc, &lights[i].position,
                   SHADER_UNIFORM_VEC3);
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
  Engine::log(Log::INFO,
           TextFormat("Astro %s selected",
                      currentFocusedAstro != nullptr
                          ? currentFocusedAstro->instance.data.name.c_str()
                          : "NULL"));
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
#pragma endregion

#pragma region GENERATION
void StarSystemScene::Generate() {
  // load AstroData
  float mass = generator.config.mainAstroMassRange.GetRandomValue();
  astroData = AstroData::Generate(mass, generator.config.maxRecursionDepth);
  int astroCount = astroData.GetTreeAstroCount();
  astroInstances.reserve(astroCount);
  systemModelAstros.reserve(astroCount);
  mainAstro = GenerateAstroTree(astroData);

  lights.clear();
  lightSourceAstros.clear();
  CreateLights(*mainAstro);
}
SystemModelAstro *StarSystemScene::GenerateAstroTree(const AstroData &data) {
  astroInstances.push_back(UntiledAstroInstance(data));
  UntiledAstroInstance *instance = &astroInstances.back();
  instance->Generate();
  systemModelAstros.push_back(SystemModelAstro(*instance));
  SystemModelAstro *systemModel = &systemModelAstros.back();
  systemModel->SetModelOrbitRadius(data.orbitRadius);
  for (int i = 0; i < data.children.size(); ++i) {
    SystemModelAstro *childModel = GenerateAstroTree(data.children[i]);
    // childModel->SetModelOrbitRadius(data.radius + data.children[i].radius);
    systemModel->AddChild(childModel);
  }
  return systemModel;
}
void StarSystemScene::Clear() {
  astroInstances.clear();
  systemModelAstros.clear();
  mainAstro = nullptr;
  focusedAstro = nullptr;
  lights.clear();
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
  jsonObject[VAR_NAME(backgroundColor)] = JsonUtility::ToJson(backgroundColor);
  jsonObject[VAR_NAME(ambientColor)] = JsonUtility::ToJson(ambientColor);
  return JsonUtility::ToFile(path, jsonObject);
}
bool StarSystemScene::FromFile(const char *path) {
  Json::Value jsonObject = JsonUtility::FromFile(path);
  if (jsonObject.isNull())
    return false;
  JsonUtility::FromJson(jsonObject[VAR_NAME(camera)], &camera);
  JsonUtility::FromJson(jsonObject[VAR_NAME(cameraController)],
                        &cameraController);
  JsonUtility::FromJson(jsonObject[VAR_NAME(sizeLogaritmicScale)],
                        &sizeLogaritmicScale);
  JsonUtility::FromJson(jsonObject[VAR_NAME(distanceLogaritmicScale)],
                        &distanceLogaritmicScale);
  JsonUtility::FromJson(jsonObject[VAR_NAME(modelOrbitRadiusMultiplier)],
                        &modelOrbitRadiusMultiplier);
  JsonUtility::FromJson(jsonObject[VAR_NAME(modelMiniatureSizeRatio)],
                        &modelMiniatureSizeRatio);
  JsonUtility::FromJson(jsonObject[VAR_NAME(showOrbitDepth)], &showOrbitDepth);
  JsonUtility::FromJson(jsonObject[VAR_NAME(seed)], &seed);
  JsonUtility::FromJson(jsonObject[VAR_NAME(backgroundColor)], &backgroundColor);
  JsonUtility::FromJson(jsonObject[VAR_NAME(ambientColor)], &ambientColor);
  return true;
}
#pragma endregion
} // namespace TP