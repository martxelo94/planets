#include "system_model_astro.hpp"
#include <cmath>
#include <raymath.h>

namespace TP {

SystemModelAstro::SystemModelAstro(UntiledAstroInstance &instance)
    : instance(instance) {
  children.reserve(instance.data.children.size());
  // childrenTransform.reserve(instance.data.children.size());
}

SystemModelAstro::~SystemModelAstro() {
  // for (int i = 0; i < children.size(); ++i)
  //   delete children[i];
}

Vector2 ComputeCircularOrbitPosition(float time, float angleOffsetRadians,
                                     float orbitSpeedRadians, float radius) {
  Vector2 p = {0, 0};
  float radians = angleOffsetRadians + time * orbitSpeedRadians;
  p.x += radius * cosf(radians);
  p.y += radius * sinf(radians);
  return p;
}

// Vector3 SystemModelAstro::GetLocalOrbitPosition(float time) const {
//   if (parent == nullptr)
//     return Vector3{0,0,0};
//   float orbitSpeedRadians = instance.data.orbitSpeed;
//   float offsetRadians = instance.data.startOffsetOrbitAngleRadians;
//   Vector2 localPos = ComputeCircularOrbitPosition(
//       time, offsetRadians, orbitSpeedRadians, modelOrbitRadius);
//   return {localPos.x, 0.0f, localPos.y};
//   // TODO: rotate orbitLine
// }

void SystemModelAstro::AddChild(SystemModelAstro *childSystemModelAstro) {
  childSystemModelAstro->parent = this;
  children.push_back(childSystemModelAstro);

  // childSystemModelAstro->parentTransform = &transform;
  // childrenTransform.push_back(&childSystemModelAstro->transform);
}
// void SystemModelAstro::SetTransformParent(SystemModelAstro* parentTransform){
//   if(this->parentTransform != nullptr){
//     std::find(this->parentTransform->childrenTransform.cbegin(), )
//   }
// }

void SystemModelAstro::CreateOrbitLine() {
  // TODO: implement me
}

void SystemModelAstro::SetModelOrbitRadius(float orbitRadius) {
  modelOrbitRadius = orbitRadius;
}

void SystemModelAstro::SetModelBodySize(float size) { modelBodySize = size; }

void SystemModelAstro::SetModelBodySizeMiniaturized(float size) {
  modelBodySizeMiniaturized = size;
}

void SystemModelAstro::SetBodySize() { instance.size = currentModelBodySize; }

void SystemModelAstro::SetMiniaturized(bool isMiniaturized) {
  this->isMiniaturized = isMiniaturized;
  currentModelBodySize =
      isMiniaturized ? modelBodySizeMiniaturized : modelBodySize;
  SetBodySize();
}

Color SystemModelAstro::GetOrbitColor(float orbitRadius) {
  return WHITE; // TODO
}
SystemModelAstro *SystemModelAstro::GetChildWithSmallestModelBodySize() const {
  if (children.empty())
    return nullptr;
  SystemModelAstro *smallestChild = children[0];
  for (int i = 1; i < children.size(); ++i) {
    if (smallestChild->modelBodySize < children[i]->modelBodySize)
      continue;
    smallestChild = children[i];
  }
  return smallestChild;
}
// void SystemModelAstro::MakeCenterOfSystem() {
//   if(parent == nullptr) return;
//   parent->MakeCenterOfSystem();
// }

// void SystemModelAstro::RepositionOrbits(float time) {
//   // TODO: implement me
// }

// bool SystemModelAstro::CheckEveryAstroParentingCorrect() {
//   // TODO: implement me
// }
Vector2 SystemModelAstro::GetOrbitLocalPosition2D(float time) const {
  return ComputeCircularOrbitPosition(
      time, instance.data.startOffsetOrbitAngleRadians,
      instance.data.orbitSpeed, modelOrbitRadius);
}
Vector3 SystemModelAstro::GetOrbitLocalPosition3D(float time) const {
  // TODO: apply orbit inclination
  Vector2 localPos = GetOrbitLocalPosition2D(time);
  return {localPos.x, 0, localPos.y};
}
Vector2 SystemModelAstro::GetOrbitWorldPosition2D(float time) const {
  Vector2 parentPos = Vector2Zero();
  if (parent != nullptr)
    parentPos = parent->GetOrbitWorldPosition2D(time);
  return parentPos + GetOrbitLocalPosition2D(time);
}

Vector3 SystemModelAstro::GetOrbitWorldPosition3D(float time) const {
  // TODO: apply orbit inclination
  Vector2 worldPos = GetOrbitWorldPosition2D(time);
  return {worldPos.x, 0, worldPos.y};
}

std::string SystemModelAstro::GetTreePath() const {
  std::string path = instance.data.name;
  if (parent != nullptr)
    path = parent->GetTreePath() + "/" + path;
  return path;
}

const SystemModelAstro *
SystemModelAstro::FindByPath(const std::string &path,
                             size_t pathSearchPos) const {
  size_t foundPos = path.find_first_of('/', pathSearchPos);
  size_t pathLength = path.size() - pathSearchPos;
  if (foundPos == std::string::npos) {
    if (pathLength == instance.data.name.size() &&
        path.find(instance.data.name, pathSearchPos) != std::string::npos)
      return this;
    else
      return nullptr;
  }
  pathLength = foundPos - pathSearchPos;
  if (pathLength != instance.data.name.size())
    return nullptr;
  if (path.find(instance.data.name.c_str(), pathSearchPos,
                foundPos - pathSearchPos) == std::string::npos)
    return nullptr;
  foundPos += 1;
  const SystemModelAstro *sma = nullptr;
  for (int i = 0; i < children.size(); ++i) {
    const SystemModelAstro *found = children[i]->FindByPath(path, foundPos);
    if (found == nullptr)
      continue;
    sma = found;
    break;
  }
  return sma;
}

const SystemModelAstro *
SystemModelAstro::FindChildByName(const std::string &name) const {
  for (int i = 0; i < children.size(); ++i)
    if (children[i]->instance.data.name == name)
      return children[i];
  return nullptr;
}
// treeDepth = -1 -> NO DEPTH LIMIT
void SystemModelAstro::Draw(int treeDepth) const {
  if (treeDepth == 0)
    return;
  instance.Draw();
  for (int i = 0; i < children.size(); ++i) {
    children[i]->Draw(treeDepth - 1);
    // DrawOrbitLine(*children[i]);
  }
}
// treeDepth = -1 -> NO DEPTH LIMIT
void SystemModelAstro::UpdateOrbitPosition(int treeDepth, float time,
                                           Vector3 parentPos) {
  if (treeDepth == 0)
    return;
  Vector2 localPos = GetOrbitLocalPosition2D(time);
  instance.position = parentPos + Vector3{localPos.x, 0, localPos.y};
  for (int i = 0; i < children.size(); ++i)
    children[i]->UpdateOrbitPosition(treeDepth - 1, time, instance.position);
}
void SystemModelAstro::DrawOrbitLine(int treeDepth) const {
  if (treeDepth == 0)
    return;
  for (int i = 0; i < children.size(); ++i) {
    DrawOrbitLine(*children[i]);
    children[i]->DrawOrbitLine(treeDepth - 1);
  }
}
void SystemModelAstro::DrawOrbitLine(const SystemModelAstro &astro) const {
  Vector3 center = instance.position;
  int sections = std::max((int)astro.modelOrbitRadius, 12);
  float step = 2.0f * PI / sections;
  float currentStep = astro.instance.data.startOffsetOrbitAngleRadians;
  Vector3 startPos = center + Vector3{cosf(currentStep), 0, sinf(currentStep)} *
                                  astro.modelOrbitRadius;
  for (int i = 0; i <= sections; ++i) {
    currentStep += step;
    Vector3 endPos = center + Vector3{cosf(currentStep), 0, sinf(currentStep)} *
                                  astro.modelOrbitRadius;
    DrawLine3D(startPos, endPos, WHITE);
    startPos = endPos;
  }
}
} // namespace TP