#include "astro_config.hpp"
#include "engine/core/json_utility.hpp"
#include "engine/defines.hpp"

using namespace Engine;

namespace Game {

Json::Value AstroConfig::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(relativeOrbitingMassRatioRanges)] = JsonUtility::ToJson(relativeOrbitingMassRatioRange);
    jsonObject[VAR_NAME(massThreshold)] = JsonUtility::ToJson(massThreshold);
    jsonObject[VAR_NAME(densityRanges)] = JsonUtility::ToJson(densityRange);
    jsonObject[VAR_NAME(heightLayerRange)] = JsonUtility::ToJson(heightLayerRange);
    jsonObject[VAR_NAME(textureScaleRange)] = JsonUtility::ToJson(textureScaleRange);
    jsonObject[VAR_NAME(surfaceNoiseConfigRanges)] = JsonUtility::ToJson(surfaceNoiseConfigRanges);
    jsonObject[VAR_NAME(heightColors)] = JsonUtility::ToJson(heightColors);
    return jsonObject;
}
void AstroConfig::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(relativeOrbitingMassRatioRanges)], relativeOrbitingMassRatioRange);
    JsonUtility::FromJson(jsonObject[VAR_NAME(massThreshold)], massThreshold);
    JsonUtility::FromJson(jsonObject[VAR_NAME(densityRanges)], densityRange);
    JsonUtility::FromJson(jsonObject[VAR_NAME(heightLayerRange)], heightLayerRange);
    JsonUtility::FromJson(jsonObject[VAR_NAME(textureScaleRange)], textureScaleRange);
    JsonUtility::FromJson(jsonObject[VAR_NAME(surfaceNoiseConfigRanges)], surfaceNoiseConfigRanges);
    JsonUtility::FromJson(jsonObject[VAR_NAME(heightColors)], heightColors);
}
} // namespace Game