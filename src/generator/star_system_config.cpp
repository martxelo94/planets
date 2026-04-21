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

} // namespace TP

void JsonUtility ::Load(json_object *jsonObject,
                        TP::StarSystemConfig *object)
{
  Load(jsonObject, VAR_NAME(massDistributionCurve), &object->massDistributionCurve);
  Load(jsonObject, VAR_NAME(radiusDistMultiplier), &object->radiusDistMultiplier);
  Load(jsonObject, VAR_NAME(astrosInOrbitRange), &object->astrosInOrbitRange);
  Load(jsonObject, VAR_NAME(maxRecursionDepth), &object->maxRecursionDepth);
  Load(jsonObject, VAR_NAME(childAstroCountRanges), &object->childAstroCountRanges);
  Load(jsonObject, VAR_NAME(mainAstroMassRange), &object->mainAstroMassRange);
  Load(jsonObject, VAR_NAME(seed), &object->seed);
}
json_object *JsonUtility ::Save(const TP::StarSystemConfig &object)
{
  json_object *jsonObject = json_object_new_object();
  Save(jsonObject, VAR_NAME(massDistributionCurve), object.massDistributionCurve);
  Save(jsonObject, VAR_NAME(radiusDistMultiplier), object.radiusDistMultiplier);
  Save(jsonObject, VAR_NAME(astrosInOrbitRange), object.astrosInOrbitRange);
  Save(jsonObject, VAR_NAME(maxRecursionDepth), object.maxRecursionDepth);
  Save(jsonObject, VAR_NAME(childAstroCountRanges), object.childAstroCountRanges);
  Save(jsonObject, VAR_NAME(mainAstroMassRange), object.mainAstroMassRange);
  Save(jsonObject, VAR_NAME(seed), object.seed);
  return jsonObject;
}
