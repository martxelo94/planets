#include "generator.hpp"
#include "../definitions.h"
#include "../utility/geometry.h"

namespace TP {

Generator generator;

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

bool Generator::FromFile(const char *path) {
  json_object *jsonObject = JsonUtility::FromFile(path);
  if (jsonObject != NULL) {
    JsonUtility::FromJson(jsonObject, VAR_NAME(config), &config);
    JsonUtility::FromJson<Range<float>, AstroType::Count>(jsonObject,
                          VAR_NAME(astroRelativeOrbitingMassRatioRanges),
                          &astroRelativeOrbitingMassRatioRanges);
    JsonUtility::FromJson<Range<float>, AstroType::Count>(jsonObject, VAR_NAME(densityRanges), &densityRanges);
    JsonUtility::FromJson<float, AstroType::Count>(jsonObject, VAR_NAME(astroMassThresholds),
                          &astroMassThresholds);
    JsonUtility::FromJson(jsonObject, VAR_NAME(minMassToHaveOrbits),
                          &minMassToHaveOrbits);
    JsonUtility::FromJson(jsonObject, VAR_NAME(lowOrbitRadiusMultiplier),
                          &lowOrbitRadiusMultiplier);
    JsonUtility::FromJson(jsonObject, VAR_NAME(minOrbitableOffsetDistance),
                          &minOrbitableOffsetDistance);
    JsonUtility::FromJson(jsonObject, VAR_NAME(orbitScale), &orbitScale);
    JsonUtility::FromJson(jsonObject, VAR_NAME(orbitSpeedMultiplier),
                          &orbitSpeedMultiplier);
    JsonUtility::FromJson(jsonObject, VAR_NAME(tileArea), &tileArea);
  }
  json_object_put(jsonObject);
  return jsonObject != NULL;
}
bool Generator ::ToFile(const char *path) const {
  json_object *jsonObject = json_object_new_object();
  JsonUtility::ToJson(jsonObject, VAR_NAME(config), config);
  JsonUtility::ToJson<Range<float>, AstroType::Count>(jsonObject,
                      VAR_NAME(astroRelativeOrbitingMassRatioRanges),
                      astroRelativeOrbitingMassRatioRanges);
  JsonUtility::ToJson<Range<float>, AstroType::Count>(jsonObject, VAR_NAME(densityRanges), densityRanges);
  JsonUtility::ToJson<float, AstroType::Count>(jsonObject, VAR_NAME(astroMassThresholds),
                      astroMassThresholds);
  JsonUtility::ToJson(jsonObject, VAR_NAME(minMassToHaveOrbits),
                      minMassToHaveOrbits);
  JsonUtility::ToJson(jsonObject, VAR_NAME(lowOrbitRadiusMultiplier),
                      lowOrbitRadiusMultiplier);
  JsonUtility::ToJson(jsonObject, VAR_NAME(minOrbitableOffsetDistance),
                      minOrbitableOffsetDistance);
  JsonUtility::ToJson(jsonObject, VAR_NAME(orbitScale), orbitScale);
  JsonUtility::ToJson(jsonObject, VAR_NAME(orbitSpeedMultiplier),
                      orbitSpeedMultiplier);
  JsonUtility::ToJson(jsonObject, VAR_NAME(tileArea), tileArea);
  bool success = JsonUtility::ToFile(path, jsonObject);
  json_object_put(jsonObject);
  return success;
}
} // namespace TP