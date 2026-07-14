#include "astro_config.hpp"
#include "engine/core/json_utility.hpp"
#include "engine/defines.hpp"
#include "engine/graphics/color.hpp"

using namespace Engine;

namespace Game {
Engine::Color32 AstroConfig::GetHeightColor(float height) const {
    // return Color32::white;  // TODO borrar
    Color32 c = heightColors[0].second;
    for (int i = 0; i < heightColors.size(); ++i) {
        if (heightColors[i].first > height)
            break;
        c = heightColors[i].second;
    }
    return c;
}

Json::Value AstroConfig::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(relativeOrbitingMassRatioRanges)] = JsonUtility::ToJson(relativeOrbitingMassRatioRanges);
    jsonObject[VAR_NAME(massThreshold)] = JsonUtility::ToJson(massThreshold);
    jsonObject[VAR_NAME(densityRanges)] = JsonUtility::ToJson(densityRanges);
    jsonObject[VAR_NAME(textureScaleRange)] = JsonUtility::ToJson(textureScaleRange);
    jsonObject[VAR_NAME(surfaceNoiseConfigRanges)] = JsonUtility::ToJson(surfaceNoiseConfigRanges);
    jsonObject[VAR_NAME(heightColors)] = JsonUtility::ToJson(heightColors);
    return jsonObject;
}
void AstroConfig::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(relativeOrbitingMassRatioRanges)], relativeOrbitingMassRatioRanges);
    JsonUtility::FromJson(jsonObject[VAR_NAME(massThreshold)], massThreshold);
    JsonUtility::FromJson(jsonObject[VAR_NAME(densityRanges)], densityRanges);
    JsonUtility::FromJson(jsonObject[VAR_NAME(textureScaleRange)], textureScaleRange);
    JsonUtility::FromJson(jsonObject[VAR_NAME(surfaceNoiseConfigRanges)], surfaceNoiseConfigRanges);
    JsonUtility::FromJson(jsonObject[VAR_NAME(heightColors)], heightColors);
}
} // namespace Game