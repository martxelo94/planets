#include "generator.hpp"
#include "../definitions.h"
#include "../utility/geometry.h"

namespace TP
{

  Generator generator;

  float Generator::GetRandomRelativeOrbitingMassRatio(AstroType type) const
  {
    return astroRelativeOrbitingMassRatioRanges[type].GetRandomValue();
  }
  float Generator::GetRandomDensity(AstroType type) const
  {
    return densityRanges[type].GetRandomValue();
  }
  AstroType Generator::GetAstroTypeFromMass(float mass) const
  {
    AstroType type = (AstroType)0;
    for (int i = type + 1; i < AstroType::Count; ++i)
    {
      if (astroMassThresholds[i] > mass)
        break;
      type = (AstroType)i;
    }
    return type;
  }

  float Generator::ComputeRadiusFromTileCount(int tileCount) const
  {
    return ComputeSphereRadiusFromArea(tileCount * tileArea);
  }
  int Generator::ComputeTileCountFromRadius(float radius) const
  {
    return (int)(ComputeSphereArea(radius) / (float)tileArea);
  }

  bool Generator ::FromFile(const char *path)
  {
    json_object *jsonObject = JsonUtility::FromFile(path);
    if (jsonObject != NULL)
    {

      JsonUtility::Load(jsonObject, VAR_NAME(config), &config);
      JsonUtility::Load(jsonObject,
                        VAR_NAME(astroRelativeOrbitingMassRatioRanges),
                        &astroRelativeOrbitingMassRatioRanges);
      JsonUtility::Load(jsonObject, VAR_NAME(densityRanges), &densityRanges);
      JsonUtility::Load(jsonObject, VAR_NAME(astroMassThresholds),
                        &astroMassThresholds);
      JsonUtility::Load(jsonObject, VAR_NAME(minMassToHaveOrbits),
                        &minMassToHaveOrbits);
      JsonUtility::Load(jsonObject, VAR_NAME(lowOrbitRadiusMultiplier),
                        &lowOrbitRadiusMultiplier);
      JsonUtility::Load(jsonObject, VAR_NAME(minOrbitableOffsetDistance),
                        &minOrbitableOffsetDistance);
      JsonUtility::Load(jsonObject, VAR_NAME(orbitScale), &orbitScale);
      JsonUtility::Load(jsonObject, VAR_NAME(orbitSpeedMultiplier),
                        &orbitSpeedMultiplier);
      JsonUtility::Load(jsonObject, VAR_NAME(tileArea), &tileArea);
    }
    json_object_put(jsonObject);
    return jsonObject != NULL;
  }
  bool Generator ::ToFile(const char *path) const
  {
    json_object *jsonObject = json_object_new_object();
    JsonUtility::Save(jsonObject, VAR_NAME(config), config);
    JsonUtility::Save(jsonObject, VAR_NAME(astroRelativeOrbitingMassRatioRanges),
                      astroRelativeOrbitingMassRatioRanges);
    JsonUtility::Save(jsonObject, VAR_NAME(densityRanges), densityRanges);
    JsonUtility::Save(jsonObject, VAR_NAME(astroMassThresholds),
                      astroMassThresholds);
    JsonUtility::Save(jsonObject, VAR_NAME(minMassToHaveOrbits),
                      minMassToHaveOrbits);
    JsonUtility::Save(jsonObject, VAR_NAME(lowOrbitRadiusMultiplier),
                      lowOrbitRadiusMultiplier);
    JsonUtility::Save(jsonObject, VAR_NAME(minOrbitableOffsetDistance),
                      minOrbitableOffsetDistance);
    JsonUtility::Save(jsonObject, VAR_NAME(orbitScale), orbitScale);
    JsonUtility::Save(jsonObject, VAR_NAME(orbitSpeedMultiplier),
                      orbitSpeedMultiplier);
    JsonUtility::Save(jsonObject, VAR_NAME(tileArea), tileArea);
    bool success = JsonUtility::ToFile(path, jsonObject);
    json_object_put(jsonObject);
    return success;
  }
} // namespace TP