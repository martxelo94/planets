#include "astro_data.hpp"
#include "../definitions.h"
#include "../generator/generator.hpp"
#include "../physics/physics.hpp"
#include "../utility/random.hpp"
#include "astro_type.hpp"
#include <cassert>
#include <json/value.h>
#include <raylib.h>

namespace TP {

AstroData AstroData::Generate(float mass, int orbitDepth,
                              AstroData *parentAstroData, int childIndex) {
  AstroData astroData;
  astroData.SetProperties(mass);
  if (childIndex >= 0)
    astroData.name += (char)('A' + childIndex);
  astroData.path = parentAstroData == nullptr
                       ? astroData.name
                       : TextFormat("%s/%s", parentAstroData->path.c_str(),
                                    astroData.name.c_str());

  if (orbitDepth > 0 && mass > generator.minMassToHaveOrbits) {
    int orbitCount =
        generator.config.GetRandomAstroCountFromRange(astroData.type);
    astroData.children.reserve(orbitCount);
    std::vector<float> orbitMassRatios =
        generator.config.GetOrbitMassDistribution(orbitCount);
    float astroOrbitsMassRatio =
        generator.GetRandomRelativeOrbitingMassRatio(astroData.type);
    float massInAllOrbits = mass * astroOrbitsMassRatio;
    float orbitRadiusAcc = astroData.rocheRadius;
    for (int i = 0; i < orbitCount; ++i) {
      float massInOrbit = orbitMassRatios[i] * massInAllOrbits;
      AstroData orbitAstroData =
          Generate(massInOrbit, orbitDepth - 1, &astroData, i);
      float lastChildOrbitRadius =
          orbitAstroData.children.empty()
              ? orbitAstroData.gravityWellRadius + orbitAstroData.orbitRadius
              : orbitAstroData.children.back().gravityWellRadius +
                    orbitAstroData.children.back().orbitRadius;
      orbitRadiusAcc += lastChildOrbitRadius;
      orbitAstroData.orbitRadius = orbitRadiusAcc;
      orbitRadiusAcc += lastChildOrbitRadius;
      astroData.children.push_back(std::move(orbitAstroData));
    }
    assert(astroData.gravityWellRadius >= astroData.rocheRadius);
    astroData.gravityWellRadius = orbitRadiusAcc;
  }
  return astroData;
}

void AstroData::TreeComputeOrbitSpeed() {
  for (int i = 0; i < children.size(); ++i) {
    AstroData &child = children[i];
    child.orbitSpeed =
        physics.ComputeEscapeSpeed(mass, 1.0f / child.orbitRadius);
    child.TreeComputeOrbitSpeed();
  }
}

void AstroData::SetProperties(float mass) {
  this->mass = mass;
  type = generator.GetAstroTypeFromMass(mass);
  name = nameAstroType[type];
  density = generator.GetRandomDensity(type);
  rocheRadius = radius * (1 + generator.config.radiusDistMultiplier);
  gravityWellRadius = rocheRadius * (1 + generator.config.radiusDistMultiplier);
  startOffsetOrbitAngleRadians = GetRandomValue(0.0f, PI * 2);
}

void AstroData::FromJson(const Json::Value &jsonObject) {
  JsonUtility::FromJson(jsonObject[VAR_NAME(name)], &name);
  JsonUtility::FromJson(jsonObject[VAR_NAME(nameAlias)], &nameAlias);
  JsonUtility::FromJson(jsonObject[VAR_NAME(path)], &path);
  JsonUtility::FromJson(jsonObject[VAR_NAME(type)], (int *)&type);
  JsonUtility::FromJson(jsonObject[VAR_NAME(mass)], &mass);
  JsonUtility::FromJson(jsonObject[VAR_NAME(density)], &density);
  JsonUtility::FromJson(jsonObject[VAR_NAME(radius)], &radius);
  JsonUtility::FromJson(jsonObject[VAR_NAME(orbitRadius)], &orbitRadius);
  JsonUtility::FromJson(jsonObject[VAR_NAME(rocheRadius)], &rocheRadius);
  JsonUtility::FromJson(jsonObject[VAR_NAME(gravityWellRadius)],
                        &gravityWellRadius);
  JsonUtility::FromJson(jsonObject[VAR_NAME(startOffsetOrbitAngleRadians)],
                        &startOffsetOrbitAngleRadians);
  JsonUtility::FromJson(jsonObject[VAR_NAME(orbitSpeed)], &orbitSpeed);
  JsonUtility::FromJson(jsonObject[VAR_NAME(rotationSpeed)], &rotationSpeed);
}
Json::Value AstroData::ToJson() const {
  Json::Value jsonObject = Json::Value(Json::objectValue);
  jsonObject[VAR_NAME(name)] = JsonUtility::ToJson(name);
  jsonObject[VAR_NAME(nameAlias)] = JsonUtility::ToJson(nameAlias);
  jsonObject[VAR_NAME(path)] = JsonUtility::ToJson(path);
  jsonObject[VAR_NAME(type)] = JsonUtility::ToJson((int)type);
  jsonObject[VAR_NAME(mass)] = JsonUtility::ToJson(mass);
  jsonObject[VAR_NAME(density)] = JsonUtility::ToJson(density);
  jsonObject[VAR_NAME(radius)] = JsonUtility::ToJson(radius);
  jsonObject[VAR_NAME(orbitRadius)] = JsonUtility::ToJson(orbitRadius);
  jsonObject[VAR_NAME(rocheRadius)] = JsonUtility::ToJson(rocheRadius);
  jsonObject[VAR_NAME(gravityWellRadius)] =
      JsonUtility::ToJson(gravityWellRadius);
  jsonObject[VAR_NAME(startOffsetOrbitAngleRadians)] =
      JsonUtility::ToJson(startOffsetOrbitAngleRadians);
  jsonObject[VAR_NAME(orbitSpeed)] = JsonUtility::ToJson(orbitSpeed);
  jsonObject[VAR_NAME(rotationSpeed)] = JsonUtility::ToJson(rotationSpeed);
  return jsonObject;
}
} // namespace TP
