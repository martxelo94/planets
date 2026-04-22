#include <json-c/json_object.h>
#include <json-c/json_types.h>
#include <raylib.h>
#include "star_system_config.hpp"
#include "../definitions.h"

namespace TP
{

  float StarSystemConfig::GetRandomMainAstroMassFromRange() const
  {
    return mainAstroMassRange.GetRandomValue();
  }
  float StarSystemConfig::GetMassRatioFromMainAstroMassRange(float mass) const
  {
    return (mass - mainAstroMassRange.start) /
           (mainAstroMassRange.end - mainAstroMassRange.start);
  }
  std::vector<float>
  StarSystemConfig::GetOrbitMassDistribution(int elementCount) const
  {
    std::vector<float> ratiosSum;
    ratiosSum.reserve(elementCount);
    float total = 0.0f;
    for (int i = 0; i < elementCount; ++i)
    {
      float val = massDistributionCurve.Evaluate(static_cast<float>(i) / elementCount);
      total += val;
      ratiosSum.push_back(val);
    }
    total = 1.0f / total;
    for (int i = 0; i < elementCount; ++i)
      ratiosSum[i] *= total;
    return ratiosSum;
  }
  int StarSystemConfig::GetRandomAstroCountFromRange(AstroType type) const
  {
    return childAstroCountRanges[type].GetRandomValue();
  }

  
  void StarSystemConfig::FromJson(json_object *jsonObject)
    {
      JsonUtility::FromJson(jsonObject, VAR_NAME(massDistributionCurve), &massDistributionCurve);
      JsonUtility::FromJson(jsonObject, VAR_NAME(radiusDistMultiplier), &radiusDistMultiplier);
      JsonUtility::FromJson(jsonObject, VAR_NAME(astrosInOrbitRange), &astrosInOrbitRange);
      JsonUtility::FromJson(jsonObject, VAR_NAME(maxRecursionDepth), &maxRecursionDepth);
      JsonUtility::FromJson<Range<int>, AstroType::Count>(jsonObject, VAR_NAME(childAstroCountRanges), &childAstroCountRanges);
      JsonUtility::FromJson(jsonObject, VAR_NAME(mainAstroMassRange), &mainAstroMassRange);
      JsonUtility::FromJson(jsonObject, VAR_NAME(seed), &seed);
    }
    json_object *StarSystemConfig::ToJson() const
    {
      json_object *jsonObject = json_object_new_object();
      JsonUtility::ToJson(jsonObject, VAR_NAME(massDistributionCurve), massDistributionCurve);
      JsonUtility::ToJson(jsonObject, VAR_NAME(radiusDistMultiplier), radiusDistMultiplier);
      JsonUtility::ToJson(jsonObject, VAR_NAME(astrosInOrbitRange), astrosInOrbitRange);
      JsonUtility::ToJson(jsonObject, VAR_NAME(maxRecursionDepth), maxRecursionDepth);
      JsonUtility::ToJson<Range<int>, AstroType::Count>(jsonObject, VAR_NAME(childAstroCountRanges), childAstroCountRanges);
      JsonUtility::ToJson(jsonObject, VAR_NAME(mainAstroMassRange), mainAstroMassRange);
      JsonUtility::ToJson(jsonObject, VAR_NAME(seed), seed);
      return jsonObject;
    }
    
  } // namespace TP