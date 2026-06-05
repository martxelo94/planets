#include "star_system_scene.hpp"
#include "../generator/generator.hpp"
#include "../input/keybinds.hpp"
#include <algorithm>
#include <raymath.h>

#define SELECT_PARENT_ASTRO "sel.up"
#define SELECT_CHILD_ASTRO "sel.down"
#define SELECT_NEXT_SIBLING "sel.right"
#define SELECT_PREV_SIBLING "sel.left"

namespace TP {

#pragma region SCENE
void StarSystemScene::Initialize() {

  if (!keybinds.HasAction(SELECT_PARENT_ASTRO)) {
    keybinds.AddKeyCombination(
        SELECT_PARENT_ASTRO,
        {{Keybinds::InputDevice::KEYBOARD, KEY_LEFT_CONTROL},
         {Keybinds::InputDevice::KEYBOARD, KEY_UP}});
    keybinds.AddKeyCombination(SELECT_PARENT_ASTRO,
                               {{Keybinds::InputDevice::KEYBOARD, KEY_I}});
  }
  if (!keybinds.HasAction(SELECT_CHILD_ASTRO)) {
    keybinds.AddKeyCombination(
        SELECT_CHILD_ASTRO,
        {{Keybinds::InputDevice::KEYBOARD, KEY_LEFT_CONTROL},
         {Keybinds::InputDevice::KEYBOARD, KEY_DOWN}});
    keybinds.AddKeyCombination(SELECT_CHILD_ASTRO,
                               {{Keybinds::InputDevice::KEYBOARD, KEY_K}});
  }
  if (!keybinds.HasAction(SELECT_NEXT_SIBLING)) {
    keybinds.AddKeyCombination(
        SELECT_NEXT_SIBLING,
        {{Keybinds::InputDevice::KEYBOARD, KEY_LEFT_CONTROL},
         {Keybinds::InputDevice::KEYBOARD, KEY_RIGHT}});
    keybinds.AddKeyCombination(SELECT_NEXT_SIBLING,
                               {{Keybinds::InputDevice::KEYBOARD, KEY_L}});
  }
  if (!keybinds.HasAction(SELECT_PREV_SIBLING)) {
    keybinds.AddKeyCombination(
        SELECT_PREV_SIBLING,
        {{Keybinds::InputDevice::KEYBOARD, KEY_LEFT_CONTROL},
         {Keybinds::InputDevice::KEYBOARD, KEY_LEFT}});
    keybinds.AddKeyCombination(SELECT_PREV_SIBLING,
                               {{Keybinds::InputDevice::KEYBOARD, KEY_J}});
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

  Clear();
  ToFile(jsonPath.c_str());
  JsonUtility::ToFile(RESOURCES_TESTS_PATH
                      "json/star_system_scene_astoData.json",
                      astroData.ToJson());
}

void StarSystemScene::Update() {
  SelectFocusAstro();
  cameraController.Update();
  Vector3 currentFocusedPos;
  if (focusedAstro != nullptr)
    currentFocusedPos = focusedAstro->instance.position;
  if (mainAstro != nullptr)
    mainAstro->UpdateOrbitPosition(showOrbitDepth, GetTime() * GetFrameTime(),
                                   Vector3Zero());
  if (focusedAstro != nullptr)
    focusedAstroMovement = focusedAstro->instance.position - currentFocusedPos;
  UpdateCameraOrbit();
}

void StarSystemScene::Draw() {
  BeginMode3D(camera);
  {
    if (mainAstro != nullptr)
      mainAstro->Draw(showOrbitDepth);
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

void StarSystemScene::UpdateCameraOrbit() {
  if (focusedAstro == nullptr)
    return;
  camera.target += focusedAstroMovement;
  camera.position += focusedAstroMovement;
}
void StarSystemScene::SelectFocusAstro() {
  const SystemModelAstro* currentFocusedAstro = focusedAstro;
  if (keybinds.IsKeyPressed(SELECT_PARENT_ASTRO)) {
    if (currentFocusedAstro == nullptr) {
      currentFocusedAstro = mainAstro;
    } else {
      currentFocusedAstro = currentFocusedAstro->parent ? currentFocusedAstro->parent : currentFocusedAstro;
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
        auto it =
            std::find(currentFocusedAstro->parent->children.cbegin(),
                      currentFocusedAstro->parent->children.cend(), currentFocusedAstro);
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
        auto it =
            std::find(currentFocusedAstro->parent->children.cbegin(),
                      currentFocusedAstro->parent->children.cend(), currentFocusedAstro);
        it = std::prev(it) >= currentFocusedAstro->parent->children.cbegin()
                 ? std::prev(it)
                 : std::prev(currentFocusedAstro->parent->children.cend());
        currentFocusedAstro = *it;
      }
    }
  }
  if (focusedAstro == currentFocusedAstro)
    return;

#if !NDEBUG
  TraceLog(LOG_INFO, TextFormat("Astro %s selected",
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
  Vector3 astroPos = systemModelAstro->instance.position;
  Vector3 direction = Vector3Normalize(astroPos);
  if (focusedAstro->parent == nullptr)
    direction = {0, 0, 1};
  float dist = systemModelAstro->instance.size *
               systemModelAstro->instance.data.radius * 2;
  Vector3 pos = astroPos + direction * dist;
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
}
SystemModelAstro *StarSystemScene::GenerateAstroTree(const AstroData &data) {
  astroInstances.push_back(UntiledAstroInstance(data));
  UntiledAstroInstance *instance = &astroInstances.back();
  instance->Generate();
  systemModelAstros.push_back(SystemModelAstro(*instance));
  SystemModelAstro *systemModel = &systemModelAstros.back();
  for (int i = 0; i < data.children.size(); ++i) {
    SystemModelAstro *childModel = GenerateAstroTree(data.children[i]);
    // childModel->SetModelOrbitRadius(data.radius + data.children[i].radius);
    childModel->SetModelOrbitRadius(data.orbitRadius);
    systemModel->AddChild(childModel);
  }
  return systemModel;
}
void StarSystemScene::Clear() {
  astroInstances.clear();
  systemModelAstros.clear();
  mainAstro = nullptr;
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
  return true;
}
#pragma endregion
} // namespace TP