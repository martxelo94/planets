#include "astro_data.hpp"
#include "engine/defines.hpp"
#include "engine/math/geometry.hpp"
#include "engine/core/random.hpp"
#include "engine/core/debug.hpp"
#include "game/generator/astro_config.hpp"
#include "game/generator/generator.hpp"
#include "game/physics/physics.hpp"
#include "astro_type.hpp"
#include <cassert>
#include <glm/trigonometric.hpp>
#include <json/value.h>

namespace Game {

AstroData AstroData::Generate(float mass, int orbitDepth) {
    AstroData astroData;
    astroData.SetProperties(mass);

    if (orbitDepth > 0 && mass > generator.minMassToHaveOrbits) {
        int orbitCount =
            generator.config.GetRandomAstroCountFromRange(astroData.type);
        astroData.children.reserve(orbitCount);
        std::vector<float> orbitMassRatios =
            generator.config.GetOrbitMassDistribution(orbitCount);
        float astroOrbitsMassRatio =
            generator.GetAstroConfig(astroData.type).relativeOrbitingMassRatioRange.GetRandomValue();
        float massInAllOrbits = mass * astroOrbitsMassRatio;
        float orbitRadiusAcc = astroData.rocheRadius;
        for (int i = 0; i < orbitCount; ++i) {
            float massInOrbit = orbitMassRatios[i] * massInAllOrbits;
            AstroData orbitAstroData = Generate(massInOrbit, orbitDepth - 1);
            float lastChildOrbitRadius =
                orbitAstroData.children.empty()
                    ? orbitAstroData.gravityWellRadius + orbitAstroData.orbitRadius
                    : orbitAstroData.children.back().gravityWellRadius +
                          orbitAstroData.children.back().orbitRadius;
            orbitRadiusAcc += lastChildOrbitRadius;
            orbitAstroData.orbitRadius = orbitRadiusAcc;
            orbitAstroData.orbitSpeed = physics.ComputeEscapeSpeed(
                astroData.mass, 1.0f / orbitAstroData.orbitRadius);
            orbitRadiusAcc += lastChildOrbitRadius;
            astroData.AddChild(std::move(orbitAstroData));
        }
        assert(astroData.gravityWellRadius >= astroData.rocheRadius);
        astroData.gravityWellRadius = orbitRadiusAcc;
    }
    return astroData;
}

// void AstroData::TreeComputeOrbitSpeed() {
//   for (int i = 0; i < children.size(); ++i) {
//     AstroData &child = children[i];
//     child.orbitSpeed =
//         physics.ComputeEscapeSpeed(mass, 1.0f / child.orbitRadius);
//     child.TreeComputeOrbitSpeed();
//   }
// }

void AstroData::AddChild(AstroData &&astroData) {
    astroData.name = astroData.GetChildName(children.size());
    astroData.path = TextFormat("%s/%s", path.c_str(), astroData.name.c_str());
    children.push_back(std::move(astroData));
}

void AstroData::AddChild(const AstroData &astroData) {
    AstroData copy = astroData;
    AddChild(std::move(copy));
}

const AstroData *AstroData::FindByPath(const std::string &path,
                                       size_t pathSearchPos) const {
    size_t foundPos = path.find_first_of('/', pathSearchPos);
    size_t pathLength = path.size() - pathSearchPos;
    if (foundPos == std::string::npos) {
        if (pathLength == name.size() &&
            path.find(name, pathSearchPos) != std::string::npos)
            return this;
        else
            return nullptr;
    }
    pathLength = foundPos - pathSearchPos;
    if (pathLength != name.size())
        return nullptr;
    if (path.find(name.c_str(), pathSearchPos, foundPos - pathSearchPos) ==
        std::string::npos)
        return nullptr;
    foundPos += 1;
    const AstroData *ad = nullptr;
    for (int i = 0; i < children.size(); ++i) {
        const AstroData *found = children[i].FindByPath(path, foundPos);
        if (found == nullptr)
            continue;
        ad = found;
        break;
    }
    return ad;
}

const std::string AstroData::GetChildName(int childIndex) const {
    return name + (char)('A' + childIndex);
}

void AstroData::SetProperties(float mass) {
    this->mass = mass;
    assert(mass > 0);
    type = generator.GetAstroTypeFromMass(mass);
    const AstroConfig& config = generator.GetAstroConfig(type);
    name = EnumName(type);
    path = name;
    density = config.densityRange.GetRandomValue();
    assert(density > 0);
    radius = Math::ComputeSphereRadiusFromMassAndDensity(mass, density);
    assert(radius > 0);
    rocheRadius = radius * (1 + generator.config.radiusDistMultiplier);
    gravityWellRadius = rocheRadius * (1 + generator.config.radiusDistMultiplier);
    startOffsetOrbitAngleRadians = GetRandomValue(0.0f, M_PI * 2);
    rotationSpeed = glm::radians(config.rotationSpeedRange.GetRandomValue());
}
int AstroData::GetTreeAstroCount() const {
    int count = 1; // itself
    for (int i = 0; i < children.size(); ++i)
        count += children[i].GetTreeAstroCount();
    return count;
}

#pragma region JSON

Json::Value AstroData::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(name)] = JsonUtility::ToJson(name);
    jsonObject[VAR_NAME(nameAlias)] = JsonUtility::ToJson(nameAlias);
    jsonObject[VAR_NAME(path)] = JsonUtility::ToJson(path);
    jsonObject[VAR_NAME(type)] = JsonUtility::ToJson(type);
    jsonObject[VAR_NAME(mass)] = JsonUtility::ToJson(mass);
    jsonObject[VAR_NAME(density)] = JsonUtility::ToJson(density);
    jsonObject[VAR_NAME(radius)] = JsonUtility::ToJson(radius);
    jsonObject[VAR_NAME(orbitRadius)] = JsonUtility::ToJson(orbitRadius);
    jsonObject[VAR_NAME(rocheRadius)] = JsonUtility::ToJson(rocheRadius);
    jsonObject[VAR_NAME(gravityWellRadius)] = JsonUtility::ToJson(gravityWellRadius);
    jsonObject[VAR_NAME(startOffsetOrbitAngleRadians)] = JsonUtility::ToJson(startOffsetOrbitAngleRadians);
    jsonObject[VAR_NAME(orbitSpeed)] = JsonUtility::ToJson(orbitSpeed);
    jsonObject[VAR_NAME(rotationSpeed)] = JsonUtility::ToJson(rotationSpeed);
    jsonObject[VAR_NAME(children)] = JsonUtility::ToJson(children);
    return jsonObject;
}
void AstroData::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(name)], name);
    JsonUtility::FromJson(jsonObject[VAR_NAME(nameAlias)], nameAlias);
    JsonUtility::FromJson(jsonObject[VAR_NAME(path)], path);
    JsonUtility::FromJson(jsonObject[VAR_NAME(type)], type);
    JsonUtility::FromJson(jsonObject[VAR_NAME(mass)], mass);
    JsonUtility::FromJson(jsonObject[VAR_NAME(density)], density);
    JsonUtility::FromJson(jsonObject[VAR_NAME(radius)], radius);
    JsonUtility::FromJson(jsonObject[VAR_NAME(orbitRadius)], orbitRadius);
    JsonUtility::FromJson(jsonObject[VAR_NAME(rocheRadius)], rocheRadius);
    JsonUtility::FromJson(jsonObject[VAR_NAME(gravityWellRadius)], gravityWellRadius);
    JsonUtility::FromJson(jsonObject[VAR_NAME(startOffsetOrbitAngleRadians)], startOffsetOrbitAngleRadians);
    JsonUtility::FromJson(jsonObject[VAR_NAME(orbitSpeed)], orbitSpeed);
    JsonUtility::FromJson(jsonObject[VAR_NAME(rotationSpeed)], rotationSpeed);
    JsonUtility::FromJson(jsonObject[VAR_NAME(children)], children);
}
#pragma endregion

} // namespace Game
