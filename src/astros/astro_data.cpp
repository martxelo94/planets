#include <cassert>
#include <raylib.h>
#include "../utility/random.hpp"
#include "../definitions.h"
#include "../generator/generator.hpp"
#include "../physics/physics.hpp"
#include "astro_data.hpp"
#include "astro_type.hpp"

namespace TP
{

  AstroData AstroData::Generate(float mass, int orbitDepth,
                                AstroData *parentAstroData, int childIndex)
  {
    AstroData astroData;
    astroData.SetProperties(mass);
    if (childIndex >= 0)
      astroData.name += (char)('A' + childIndex);
    astroData.path = parentAstroData == nullptr
                         ? astroData.name
                         : TextFormat("%s/%s", parentAstroData->path.c_str(),
                                      astroData.name.c_str());

    if (orbitDepth > 0 && mass > generator.minMassToHaveOrbits)
    {
      int orbitCount =
          generator.config.GetRandomAstroCountFromRange(astroData.type);
      astroData.children.reserve(orbitCount);
      std::vector<float> orbitMassRatios =
          generator.config.GetOrbitMassDistribution(orbitCount);
      float astroOrbitsMassRatio =
          generator.GetRandomRelativeOrbitingMassRatio(astroData.type);
      float massInAllOrbits = mass * astroOrbitsMassRatio;
      float orbitRadiusAcc = astroData.rocheRadius;
      for (int i = 0; i < orbitCount; ++i)
      {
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

  void AstroData::TreeComputeOrbitSpeed()
  {
    for (int i = 0; i < children.size(); ++i)
    {
      AstroData &child = children[i];
      child.orbitSpeed =
          physics.ComputeEscapeSpeed(mass, 1.0f / child.orbitRadius);
      child.TreeComputeOrbitSpeed();
    }
  }

  void AstroData::SetProperties(float mass)
  {
    this->mass = mass;
    type = generator.GetAstroTypeFromMass(mass);
    name = nameAstroType[type];
    density = generator.GetRandomDensity(type);
    rocheRadius = radius * (1 + generator.config.radiusDistMultiplier);
    gravityWellRadius = rocheRadius * (1 + generator.config.radiusDistMultiplier);
    startOffsetOrbitAngleRadians = GetRandomValue(0.0f, PI * 2);
  }

  
  void AstroData::FromJson(json_object *jsonObject)
  {
    JsonUtility::FromJson(jsonObject, VAR_NAME(name), &name);
    JsonUtility::FromJson(jsonObject, VAR_NAME(nameAlias), &nameAlias);
    JsonUtility::FromJson(jsonObject, VAR_NAME(path), &path);
    JsonUtility::FromJson(jsonObject, VAR_NAME(type), (int *)&type);
    JsonUtility::FromJson(jsonObject, VAR_NAME(mass), &mass);
    JsonUtility::FromJson(jsonObject, VAR_NAME(density), &density);
    JsonUtility::FromJson(jsonObject, VAR_NAME(radius), &radius);
    JsonUtility::FromJson(jsonObject, VAR_NAME(orbitRadius), &orbitRadius);
    JsonUtility::FromJson(jsonObject, VAR_NAME(rocheRadius), &rocheRadius);
    JsonUtility::FromJson(jsonObject, VAR_NAME(gravityWellRadius), &gravityWellRadius);
    JsonUtility::FromJson(jsonObject, VAR_NAME(startOffsetOrbitAngleRadians),&startOffsetOrbitAngleRadians);
    JsonUtility::FromJson(jsonObject, VAR_NAME(orbitSpeed), &orbitSpeed);
    JsonUtility::FromJson(jsonObject, VAR_NAME(rotationSpeed), &rotationSpeed);
  }
  json_object *AstroData::ToJson() const
{
  json_object *jsonObject = json_object_new_object();
  JsonUtility::ToJson(jsonObject, VAR_NAME(name), name);
  JsonUtility::ToJson(jsonObject, VAR_NAME(nameAlias), nameAlias);
  JsonUtility::ToJson(jsonObject, VAR_NAME(path), path);
  JsonUtility::ToJson(jsonObject, VAR_NAME(type), (int)type);
  JsonUtility::ToJson(jsonObject, VAR_NAME(mass), mass);
  JsonUtility::ToJson(jsonObject, VAR_NAME(density), density);
  JsonUtility::ToJson(jsonObject, VAR_NAME(radius), radius);
  JsonUtility::ToJson(jsonObject, VAR_NAME(orbitRadius), orbitRadius);
  JsonUtility::ToJson(jsonObject, VAR_NAME(rocheRadius), rocheRadius);
  JsonUtility::ToJson(jsonObject, VAR_NAME(gravityWellRadius), gravityWellRadius);
  JsonUtility::ToJson(jsonObject, VAR_NAME(startOffsetOrbitAngleRadians),startOffsetOrbitAngleRadians);
  JsonUtility::ToJson(jsonObject, VAR_NAME(orbitSpeed), orbitSpeed);
  JsonUtility::ToJson(jsonObject, VAR_NAME(rotationSpeed), rotationSpeed);
  return jsonObject;
}
} // namespace TP

JSON_PARSE_C_IMPL(TP::AstroData)