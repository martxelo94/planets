#include "astro_instance_tree.hpp"
#include "engine/graphics/primitive.hpp"
#include "engine/core/debug.hpp"

using namespace Engine;

namespace Game {

namespace {

vec2 ComputeCircularOrbitPosition(float time, float angleOffsetRadians,
                                  float orbitSpeedRadians, float radius) {
    vec2 p = {0, 0};
    float radians = angleOffsetRadians + time * orbitSpeedRadians;
    p.x += radius * cosf(radians);
    p.y += radius * sinf(radians);
    return p;
}
} // namespace

// AstroInstanceTree::AstroInstanceTree(AstroInstance &instance)
//     : instance(instance) {
//     children.reserve(instance.data.children.size());
//     // childrenTransform.reserve(instance.data.children.size());
// }
AstroInstanceTree::AstroInstanceTree(const AstroData &data)
    : instance(data) {
    children.reserve(data.children.size());
}
AstroInstanceTree::~AstroInstanceTree() {
    // for (int i = 0; i < children.size(); ++i)
    //   delete children[i];
}

// vec3 AstroInstanceTree::GetLocalOrbitPosition(float time) const {
//   if (parent == nullptr)
//     return vec3{0,0,0};
//   float orbitSpeedRadians = instance.data.orbitSpeed;
//   float offsetRadians = instance.data.startOffsetOrbitAngleRadians;
//   vec2 localPos = ComputeCircularOrbitPosition(
//       time, offsetRadians, orbitSpeedRadians, modelOrbitRadius);
//   return {localPos.x, 0.0f, localPos.y};
//   // TODO: rotate orbitLine
// }

void AstroInstanceTree::AddChild(AstroInstanceTree &childSystemModelAstro) {
    childSystemModelAstro.parent = this;
    children.push_back(&childSystemModelAstro);

    // childSystemModelAstro->parentTransform = &transform;
    // childrenTransform.push_back(&childSystemModelAstro->transform);
}
void AstroInstanceTree::SetTreeLevelRecursive(uint32_t currentLevel) {
    assert(currentLevel > 0);
    _treeLevel = currentLevel;
    for (int i = 0; i < children.size(); ++i) {
        children[i]->SetTreeLevelRecursive(currentLevel + 1);
    }
}
// void AstroInstanceTree::SetTransformParent(AstroInstanceTree* parentTransform){
//   if(this->parentTransform != nullptr){
//     std::find(this->parentTransform->childrenTransform.cbegin(), )
//   }
// }

// void AstroInstanceTree::CreateOrbitLine() {
//     // TODO: implement me
// }

void AstroInstanceTree::SetModelOrbitRadius(float orbitRadius) {
    _modelOrbitRadius = orbitRadius;
}

// void AstroInstanceTree::SetModelBodySize(float size) { _modelBodySize = size; }

// void AstroInstanceTree::SetModelBodySizeMiniaturized(float size) {
//   _modelBodySizeMiniaturized = size;
// }

// void AstroInstanceTree::SetBodySize() { instance.size = _currentModelBodySize; }

// void AstroInstanceTree::SetMiniaturized(bool isMiniaturized) {
//   this->_isMiniaturized = isMiniaturized;
//   _currentModelBodySize =
//       isMiniaturized ? _modelBodySizeMiniaturized : _modelBodySize;
//   SetBodySize();
// }

Color32 AstroInstanceTree::GetOrbitColor(float orbitRadius) {
    return Color32::white; // TODO
}
AstroInstanceTree *AstroInstanceTree::GetChildWithSmallestModelBodySize() const {
    if (children.empty())
        return nullptr;
    AstroInstanceTree *smallestChild = children[0];
    for (int i = 1; i < children.size(); ++i) {
        if (smallestChild->_modelBodySize < children[i]->_modelBodySize)
            continue;
        smallestChild = children[i];
    }
    return smallestChild;
}
// void AstroInstanceTree::MakeCenterOfSystem() {
//   if(parent == nullptr) return;
//   parent->MakeCenterOfSystem();
// }

// void AstroInstanceTree::RepositionOrbits(float time) {
//   // TODO: implement me
// }

// bool AstroInstanceTree::CheckEveryAstroParentingCorrect() {
//   // TODO: implement me
// }
vec2 AstroInstanceTree::GetOrbitLocalPosition2D(float time) const {
    return ComputeCircularOrbitPosition(
        time, instance.data.startOffsetOrbitAngleRadians,
        instance.data.orbitSpeed, _modelOrbitRadius);
}
vec3 AstroInstanceTree::GetOrbitLocalPosition3D(float time) const {
    // TODO: apply orbit inclination
    vec2 localPos = GetOrbitLocalPosition2D(time);
    return {localPos.x, 0, localPos.y};
}
vec2 AstroInstanceTree::GetOrbitWorldPosition2D(float time) const {
    vec2 parentPos = {0, 0};
    if (parent != nullptr)
        parentPos = parent->GetOrbitWorldPosition2D(time);
    return parentPos + GetOrbitLocalPosition2D(time);
}

vec3 AstroInstanceTree::GetOrbitWorldPosition3D(float time) const {
    // TODO: apply orbit inclination
    vec2 worldPos = GetOrbitWorldPosition2D(time);
    return {worldPos.x, 0, worldPos.y};
}

std::string AstroInstanceTree::GetTreePath() const {
    std::string path = instance.data.name;
    if (parent != nullptr)
        path = parent->GetTreePath() + "/" + path;
    return path;
}

const AstroInstanceTree *
AstroInstanceTree::FindByPath(const std::string &path,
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
    const AstroInstanceTree *sma = nullptr;
    for (int i = 0; i < children.size(); ++i) {
        const AstroInstanceTree *found = children[i]->FindByPath(path, foundPos);
        if (found == nullptr)
            continue;
        sma = found;
        break;
    }
    return sma;
}

const AstroInstanceTree *
AstroInstanceTree::FindChildByName(const std::string &name) const {
    for (int i = 0; i < children.size(); ++i)
        if (children[i]->instance.data.name == name)
            return children[i];
    return nullptr;
}
// treeDepth = -1 -> NO DEPTH LIMIT
// void AstroInstanceTree::DrawTree(int treeDepth) const {
//     if (treeDepth == 0)
//         return;
//     instance.Draw();
//     for (int i = 0; i < children.size(); ++i) {
//         children[i]->DrawTree(treeDepth - 1);
//         // DrawOrbitLine(*children[i]);
//     }
// }
// void AstroInstanceTree::Draw(int treeDepth) const {
//     if (treeDepth < _treeLevel)
//         return;
//     instance.Draw();
// }
// treeDepth = -1 -> NO DEPTH LIMIT
void AstroInstanceTree::UpdateOrbitPosition(uint32_t treeDepth, float time,
                                            vec3 parentPos) {
    if (treeDepth < _treeLevel)
        return;
    vec2 localPos = GetOrbitLocalPosition2D(time);
    instance.position = parentPos + vec3{localPos.x, 0, localPos.y};
    instance.light.position = instance.position;
    for (int i = 0; i < children.size(); ++i)
        children[i]->UpdateOrbitPosition(treeDepth, time, instance.position);
}
void AstroInstanceTree::DrawChildrenOrbitLines() const {
    for (int i = 0; i < children.size(); ++i) {
        float lineWidth = std::clamp(children[i]->instance.data.radius, 0.f, 1.f);
        glLineWidth(lineWidth);
        primitive.DrawCircle(instance.position, children[i]->instance.data.orbitRadius, {0, 1, 0});
    }
}
void AstroInstanceTree::DrawChildrenOrbitLines(uint32_t treeDepth) const {
    if (treeDepth <= _treeLevel)
        return;
    DrawChildrenOrbitLines();
}
// void AstroInstanceTree::DrawOrbitLine(int treeDepth) const {
//     if (treeDepth == 0)
//         return;
//     for (int i = 0; i < children.size(); ++i) {
//         DrawOrbitLine(*children[i]);
//         children[i]->DrawOrbitLine(treeDepth - 1);
//     }
// }
// void AstroInstanceTree::DrawOrbitLine(const AstroInstanceTree &astro) const {
//     vec3 center = instance.position;
//     int sections = std::max((int)astro._modelOrbitRadius, 12);
//     float step = 2.0f * M_PI / sections;
//     float currentStep = astro.instance.data.startOffsetOrbitAngleRadians;
//     std::vector<vec3> line(2, vec3());
//     line[0] = center + vec3{cosf(currentStep), 0, sinf(currentStep)} *
//                            astro._modelOrbitRadius;
//     for (int i = 0; i <= sections; ++i) {
//         currentStep += step;
//         line[1] = center + vec3{cosf(currentStep), 0, sinf(currentStep)} *
//                                astro._modelOrbitRadius;
//         primitive.DrawLine(line, Color32::white);
//         line[0] = line[1];
//     }
// }

#pragma region EDITOR
#if DEBUG_MODE
void AstroInstanceTree::Edit() {
    instance.Edit();

    if (!ImGui::CollapsingHeader("Children"))
        return;
    for (int i = 0; i < children.size(); ++i) {
        if (!ImGui::CollapsingHeader(TextFormat("[%d]", i)))
            continue;
        children[i]->Edit();
    }
}
#endif
#pragma endregion
} // namespace Game