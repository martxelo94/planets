#include "star_system_scene.hpp"
#include "../generator/generator.hpp"

namespace TP {

#pragma region SCENE
void StarSystemScene::Initialize() {
    FromFile(jsonPath.c_str());

}

void StarSystemScene::Free() { 
  Clear();
  ToFile(jsonPath.c_str());
}

void StarSystemScene::Update() { cameraController.Update(); }

void StarSystemScene::Draw() {
  if (mainAstro != nullptr)
    mainAstro->Draw(showOrbitDepth);
  // DrawAstroTree(*mainAstro);
}

void StarSystemScene::DrawGui(const Rectangle &rect) {
  // TODO: implement me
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
  systemModelAstros.push_back(SystemModelAstro(*instance));
  SystemModelAstro *systemModel = &systemModelAstros.back();
  for (int i = 0; i < data.children.size(); ++i) {
    SystemModelAstro *childModel = GenerateAstroTree(data.children[i]);
    systemModel->AddChild(childModel);
  }
  return systemModel;
}
void StarSystemScene::Clear() {
  astroInstances.clear();
  systemModelAstros.clear();
  mainAstro = nullptr;
}
// void StarSystemScene::DrawAstroTree(const SystemModelAstro &astroModel) const {}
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