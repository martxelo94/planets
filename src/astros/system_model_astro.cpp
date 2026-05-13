#include "system_model_astro.hpp"
#include <algorithm>
#include <cmath>
#include <raymath.h>

namespace TP {

SystemModelAstro::SystemModelAstro(AstroInstance& instance)
    : instance(instance), transform(instance.transform) {
  children.reserve(instance.data.children.size());
  childrenTransform.reserve(instance.data.children.size());
}

SystemModelAstro::~SystemModelAstro() {
  for (int i = 0; i < children.size(); ++i)
    delete children[i];
}

Vector2 ComputeCircularOrbitPosition(float time, float angleOffsetRadians, float orbitSpeedRadians, float radius){
  Vector2 p = {0,0};
  float radians = angleOffsetRadians + time * orbitSpeedRadians;
  p.x += radius * cosf(radians);
  p.y += radius * sinf(radians);
  return p;
}

void SystemModelAstro::UpdateOrbitPosition(float time) {
  if(parent == nullptr) return;
  float orbitSpeedRadians = instance.data.orbitSpeed;
  float offsetRadians = instance.data.startOffsetOrbitAngleRadians;
  Vector2 localPos = ComputeCircularOrbitPosition(time, offsetRadians, orbitSpeedRadians, modelOrbitRadius);
  instance.transform.translation = {localPos.x, 0.0f, localPos.y};
  // TODO: rotate orbitLine
}

void SystemModelAstro::AddChild(SystemModelAstro *childSystemModelAstro) {
  childSystemModelAstro->parent = this;
  children.push_back(childSystemModelAstro);

  childSystemModelAstro->parentTransform = &transform;
  childrenTransform.push_back(&childSystemModelAstro->transform);
}
void SystemModelAstro::SetTransformParent(SystemModelAstro* parentTransform){
  if(this->parentTransform != nullptr){
    std::find(this->parentTransform->childrenTransform.cbegin(), )
  }
}

void SystemModelAstro::CreateOrbitLine() {
  // TODO: implement me
}

void SystemModelAstro::SetModelOrbitRadius(float orbitRadius) {
  modelOrbitRadius = orbitRadius;
}

void SystemModelAstro::SetModelBodySize(float size) {
  modelBodySize = size;
}

void SystemModelAstro::SetModelBodySizeMiniaturized(float size) {
  modelBodySizeMiniaturized = size;
}

void SystemModelAstro::SetBodySize() {
  instance.transform.scale = Vector3Ones * currentModelBodySize;
}

void SystemModelAstro::SetMiniaturized(bool isMiniaturized) {
  this->isMiniaturized = isMiniaturized;
  currentModelBodySize = isMiniaturized? modelBodySizeMiniaturized : modelBodySize;
  SetBodySize();
}

Color SystemModelAstro::GetOrbitColor(float orbitRadius) {
  return WHITE; // TODO
}
SystemModelAstro *SystemModelAstro::GetChildWithSmallestModelBodySize() const {
  if(children.empty()) return nullptr;
  SystemModelAstro* smallestChild = children[0];
  for(int i = 1; i < children.size(); ++i){
    if(smallestChild->modelBodySize < children[i]->modelBodySize) continue;
    smallestChild = children[i];
  }
  return smallestChild;
}
void SystemModelAstro::MakeCenterOfSystem() {
  if(parent == nullptr) return;
  parent->MakeCenterOfSystem();
}

void SystemModelAstro::RepositionOrbits(float time) {
  // TODO: implement me
}

bool SystemModelAstro::CheckEveryAstroParentingCorrect() {
  // TODO: implement me
}

Vector2 SystemModelAstro::GetOrbitWorldPosition2D(float time) const {
  // TODO: implement me
}

Vector3 SystemModelAstro::GetOrbitWorldPosition3D(float time) const {
  // TODO: implement me
}

std::string SystemModelAstro::GetTreePath() const {
  // TODO: implement me
}

SystemModelAstro *SystemModelAstro::FindByPath(const std::string &path) const {
  // TODO: implement me
}

SystemModelAstro *
SystemModelAstro::FindChildByName(const std::string &name) const {
  // TODO: implement me
}


} // namespace TP