#include <json-c/json_object.h>
#include <json-c/json_types.h>
#include <raylib.h>
#include "star_system_config.hpp"
#include "../definitions.h"

namespace TP {

float StarSystemConfig::GetRandomMainAstroMassFromRange() const {
  return mainAstroMassRange.GetRandomValue();
}
float StarSystemConfig::GetMassRatioFromMainAstroMassRange(float mass) const {
  return (mass - mainAstroMassRange.start) /
         (mainAstroMassRange.end - mainAstroMassRange.start);
}
std::vector<float>
StarSystemConfig::GetOrbitMassDistribution(int elementCount) const {
  std::vector<float> ratiosSum;
  ratiosSum.reserve(elementCount);
  float total = 0.0f;
  for (int i = 0; i < elementCount; ++i) {
    float val = massDistributionCurve.Evaluate(static_cast<float>(i) / elementCount);
    total += val;
    ratiosSum.push_back(val);
  }
  total = 1.0f / total;
  for (int i = 0; i < elementCount; ++i)
    ratiosSum[i] *= total;
  return ratiosSum;
}
int StarSystemConfig::GetRandomAstroCountFromRange(AstroType type) const {
    return childAstroCountRanges[type].GetRandomValue();
}

} // namespace TP

void JsonUtility ::Load(json_object *jsonObject,
                        TP ::StarSystemConfig *object) {
    Load(jsonObject, VAR_NAME(massDistributionCurve), &object->massDistributionCurve);
    Load(jsonObject, VAR_NAME(radiusDistMultiplier), &object->radiusDistMultiplier);

    
                        }
json_object *JsonUtility ::Save(const TP ::StarSystemConfig &object) {

}
