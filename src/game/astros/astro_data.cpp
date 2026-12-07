#include "astro_data.hpp"
#include "engine/defines.hpp"
#include "engine/math/geometry.hpp"
#include "engine/core/random.hpp"
#include "engine/core/debug.hpp"
#include "game/generator/astro_config.hpp"
#include "game/generator/generator.hpp"
#include "game/physics/physics.hpp"
#include "astro_type.hpp"
#include <cassert>
#include <glm/trigonometric.hpp>
#include <json/value.h>

using namespace Engine;

namespace Game {

// void AstroData::TreeComputeOrbitSpeed() {
//   for (int i = 0; i < children.size(); ++i) {
//     AstroData &child = children[i];
//     child.orbitSpeed =
//         physics.ComputeEscapeSpeed(mass, 1.0f / child.orbitRadius);
//     child.TreeComputeOrbitSpeed();
//   }
// }

void AstroData::SetProperties(float mass) {
    this->mass = mass;
    assert(mass > 0);
    type = generator.GetAstroTypeFromMass(mass);
    const AstroConfig &config = generator.GetAstroConfig(type);
    name = EnumName(type);
    path = name;
    density = config.densityRange.GetRandomValue();
    assert(density > 0);
    radius = Math::ComputeSphereRadiusFromMassAndDensity(mass, density);
    assert(radius > 0);
    rocheRadius = radius * (1 + generator.config.radiusDistMultiplier);
    gravityWellRadius = rocheRadius * (1 + generator.config.radiusDistMultiplier);
    startOffsetOrbitAngle = GetRandomValue(0.0f, M_PI * 2);
    rotationSpeed = glm::radians(config.rotationSpeedRange.GetRandomValue());
}

#pragma region JSON

Json::Value AstroData::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(name)] = JsonUtility::ToJson(name);
    jsonObject[VAR_NAME(nameAlias)] = JsonUtility::ToJson(nameAlias);
    jsonObject[VAR_NAME(path)] = JsonUtility::ToJson(path);
    jsonObject[VAR_NAME(type)] = JsonUtility::ToJson(type);
    jsonObject[VAR_NAME(mass)] = JsonUtility::ToJson(mass);
    jsonObject[VAR_NAME(density)] = JsonUtility::ToJson(density);
    jsonObject[VAR_NAME(radius)] = JsonUtility::ToJson(radius);
    jsonObject[VAR_NAME(orbitRadius)] = JsonUtility::ToJson(orbitRadius);
    jsonObject[VAR_NAME(rocheRadius)] = JsonUtility::ToJson(rocheRadius);
    jsonObject[VAR_NAME(gravityWellRadius)] = JsonUtility::ToJson(gravityWellRadius);
    jsonObject[VAR_NAME(startOffsetOrbitAngle)] = JsonUtility::ToJson(glm::degrees(startOffsetOrbitAngle));
    jsonObject[VAR_NAME(orbitSpeed)] = JsonUtility::ToJson(glm::degrees(orbitSpeed));
    jsonObject[VAR_NAME(rotationSpeed)] = JsonUtility::ToJson(glm::degrees(rotationSpeed));
    return jsonObject;
}
void AstroData::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(name)], name);
    JsonUtility::FromJson(jsonObject[VAR_NAME(nameAlias)], nameAlias);
    JsonUtility::FromJson(jsonObject[VAR_NAME(path)], path);
    JsonUtility::FromJson(jsonObject[VAR_NAME(type)], type);
    JsonUtility::FromJson(jsonObject[VAR_NAME(mass)], mass);
    JsonUtility::FromJson(jsonObject[VAR_NAME(density)], density);
    JsonUtility::FromJson(jsonObject[VAR_NAME(radius)], radius);
    JsonUtility::FromJson(jsonObject[VAR_NAME(orbitRadius)], orbitRadius);
    JsonUtility::FromJson(jsonObject[VAR_NAME(rocheRadius)], rocheRadius);
    JsonUtility::FromJson(jsonObject[VAR_NAME(gravityWellRadius)], gravityWellRadius);
    JsonUtility::FromJson(jsonObject[VAR_NAME(startOffsetOrbitAngle)], startOffsetOrbitAngle);
    startOffsetOrbitAngle = glm::radians(startOffsetOrbitAngle);
    JsonUtility::FromJson(jsonObject[VAR_NAME(orbitSpeed)], orbitSpeed);
    orbitSpeed = glm::radians(orbitSpeed);
    JsonUtility::FromJson(jsonObject[VAR_NAME(rotationSpeed)], rotationSpeed);
    rotationSpeed = glm::radians(rotationSpeed);
}
#pragma endregion

} // namespace Game
