#include "generator.hpp"
#include "engine/core/definitions.h"
#include "engine/core/geometry.h"
#include <json/value.h>

namespace TP {

Generator generator;

Generator::Generator() {
  FromFile(RESOURCES_PATH "json/singleton/generator.json");
}

Generator::~Generator() {
  ToFile(RESOURCES_PATH "json/singleton/generator.json");
}
float Generator::GetRandomRelativeOrbitingMassRatio(AstroType type) const {
  return astroRelativeOrbitingMassRatioRanges[type].GetRandomValue();
}
float Generator::GetRandomDensity(AstroType type) const {
  return densityRanges[type].GetRandomValue();
}
AstroType Generator::GetAstroTypeFromMass(float mass) const {
  AstroType type = (AstroType)0;
  for (int i = type + 1; i < AstroType::Count; ++i) {
    if (astroMassThresholds[i] > mass)
      break;
    type = (AstroType)i;
  }
  return type;
}

float Generator::ComputeRadiusFromTileCount(int tileCount) const {
  return ComputeSphereRadiusFromArea(tileCount * tileArea);
}
int Generator::ComputeTileCountFromRadius(float radius) const {
  return (int)(ComputeSphereArea(radius) / (float)tileArea);
}
AstroInstance *Generator::CreateAstroInstance(AstroType type,
                                              const AstroData &data) const {
  switch (type) {
  case AstroType::ROCKY_PLANET:

    break;
  case AstroType::GAS_GIANT:

    break;
  case AstroType::STAR:

    break;
    default:
    break;
  };
  return nullptr;
}

bool Generator::FromFile(const char *path) {
  Json::Value jsonObject = JsonUtility::FromFile(path);
  if (jsonObject.isNull())
    return false;

  JsonUtility::FromJson(jsonObject[VAR_NAME(config)], &config);
  JsonUtility::FromJson(
      jsonObject[VAR_NAME(astroRelativeOrbitingMassRatioRanges)],
      &astroRelativeOrbitingMassRatioRanges);
  JsonUtility::FromJson(jsonObject[VAR_NAME(densityRanges)], &densityRanges);
  JsonUtility::FromJson(jsonObject[VAR_NAME(astroMassThresholds)],
                        &astroMassThresholds);
  JsonUtility::FromJson(jsonObject[VAR_NAME(minMassToHaveOrbits)],
                        &minMassToHaveOrbits);
  JsonUtility::FromJson(jsonObject[VAR_NAME(lowOrbitRadiusMultiplier)],
                        &lowOrbitRadiusMultiplier);
  JsonUtility::FromJson(jsonObject[VAR_NAME(minOrbitableOffsetDistance)],
                        &minOrbitableOffsetDistance);
  JsonUtility::FromJson(jsonObject[VAR_NAME(orbitScale)], &orbitScale);
  JsonUtility::FromJson(jsonObject[VAR_NAME(orbitSpeedMultiplier)],
                        &orbitSpeedMultiplier);
  JsonUtility::FromJson(jsonObject[VAR_NAME(tileArea)], &tileArea);

  return true;
}
bool Generator ::ToFile(const char *path) const {
  Json::Value jsonObject = Json::Value(Json::objectValue);
  jsonObject[VAR_NAME(config)] = JsonUtility::ToJson(config);
  jsonObject[VAR_NAME(astroRelativeOrbitingMassRatioRanges)] =
      JsonUtility::ToJson(astroRelativeOrbitingMassRatioRanges);
  jsonObject[VAR_NAME(densityRanges)] = JsonUtility::ToJson(densityRanges);
  jsonObject[VAR_NAME(astroMassThresholds)] =
      JsonUtility::ToJson(astroMassThresholds);
  jsonObject[VAR_NAME(minMassToHaveOrbits)] =
      JsonUtility::ToJson(minMassToHaveOrbits);
  jsonObject[VAR_NAME(lowOrbitRadiusMultiplier)] =
      JsonUtility::ToJson(lowOrbitRadiusMultiplier);
  jsonObject[VAR_NAME(minOrbitableOffsetDistance)] =
      JsonUtility::ToJson(minOrbitableOffsetDistance);
  jsonObject[VAR_NAME(orbitScale)] = JsonUtility::ToJson(orbitScale);
  jsonObject[VAR_NAME(orbitSpeedMultiplier)] =
      JsonUtility::ToJson(orbitSpeedMultiplier);
  jsonObject[VAR_NAME(tileArea)] = JsonUtility::ToJson(tileArea);
  return JsonUtility::ToFile(path, jsonObject);
}
} // namespace TP