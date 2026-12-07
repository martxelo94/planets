#include "star_system_config.hpp"
#include "engine/defines.hpp"

using namespace Engine;

namespace Game {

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
        const float t = static_cast<float>(i) / elementCount;
        float value = 0;
        bool resultCurveEval = massDistributionCurve.Evaluate(value, t);
        // value = 1; // TODO: quitar esto
        total += value;
        ratiosSum.push_back(value);
    }
    total = 1.0f / total;
    for (int i = 0; i < elementCount; ++i)
        ratiosSum[i] *= total;
    return ratiosSum;
}
int StarSystemConfig::GetRandomAstroCountFromRange(AstroType type) const {
    return childAstroCountRanges[type].GetRandomValue();
}

Json::Value StarSystemConfig::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(massDistributionCurve)] =
        JsonUtility::ToJson(massDistributionCurve);
    jsonObject[VAR_NAME(radiusDistMultiplier)] =
        JsonUtility::ToJson(radiusDistMultiplier);
    // jsonObject[VAR_NAME(astrosInOrbitRange)] =
    //     JsonUtility::ToJson(astrosInOrbitRange);
    jsonObject[VAR_NAME(maxRecursionDepth)] =
        JsonUtility::ToJson(maxRecursionDepth);
    jsonObject[VAR_NAME(childAstroCountRanges)] =
        JsonUtility::ToJson(childAstroCountRanges);
    jsonObject[VAR_NAME(mainAstroMassRange)] =
        JsonUtility::ToJson(mainAstroMassRange);
    jsonObject[VAR_NAME(seed)] = JsonUtility::ToJson(seed);
    return jsonObject;
}
void StarSystemConfig::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(massDistributionCurve)],
                          massDistributionCurve);
    JsonUtility::FromJson(jsonObject[VAR_NAME(radiusDistMultiplier)],
                          radiusDistMultiplier);
    // JsonUtility::FromJson(jsonObject[VAR_NAME(astrosInOrbitRange)],
    //                       &astrosInOrbitRange);
    JsonUtility::FromJson(jsonObject[VAR_NAME(maxRecursionDepth)],
                          maxRecursionDepth);
    JsonUtility::FromJson(jsonObject[VAR_NAME(childAstroCountRanges)],
                          childAstroCountRanges);
    JsonUtility::FromJson(jsonObject[VAR_NAME(mainAstroMassRange)],
                          mainAstroMassRange);
    JsonUtility::FromJson(jsonObject[VAR_NAME(seed)], seed);
}

} // namespace Game