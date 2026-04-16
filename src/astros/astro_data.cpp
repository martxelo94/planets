#include <raylib.h>
#include <cassert>

#include "../generator/generator.hpp"
#include "astro_data.hpp"
#include "astro_type.hpp"

namespace TP {

AstroData AstroData::Generate(float mass, int orbitDepth,
                              AstroData *parentAstroData, int childIndex) {
  AstroData astroData;
  astroData.SetProperties(mass);
  if (childIndex >= 0)
    astroData.name += (char)('A' + childIndex);
  astroData.path = parentAstroData == nullptr
                       ? astroData.name
                       : TextFormat("%s/%s", parentAstroData->path.c_str(),
                                    astroData.name.c_str());

  if (orbitDepth > 0 && mass > generator.minMassToHaveOrbits) {
    int orbitCount =
        generator.config.GetRandomAstroCountFromRange(astroData.type);
    astroData.children.reserve(orbitCount);
    std::vector<float> orbitMassRatios =
        generator.config.GetOrbitMassDistribution(orbitCount);
    float astroOrbitsMassRatio =
        generator.GetRandomRelativeOrbitingMassRatio(astroData.type);
    float massInAllOrbits = mass * astroOrbitsMassRatio;
    float orbitRadiusAcc = astroData.rocheRadius;
    for (int i = 0; i < orbitCount; ++i) {
      float massInOrbit = orbitMassRatios[i] * massInAllOrbits;
      AstroData orbitAstroData =
          Generate(massInOrbit, orbitDepth - 1, &astroData, i);
      float lastChildOrbitRadius =
          orbitAstroData.children.empty()
              ? orbitAstroData.gravityWellRadius + orbitAstroData.orbitRadius
              : orbitAstroData.children.back().gravityWellRadius +
                    orbitAstroData.children.back().orbitRadius;
      orbitRadiusAcc += lastChildOrbitRadius;
      orbitAstroData.orbitRadius = orbitRadiusAcc;
      orbitRadiusAcc += lastChildOrbitRadius;
      astroData.children.push_back(std::move(orbitAstroData));
    }
    assert(astroData.gravityWellRadius >= astroData.rocheRadius);
    astroData.gravityWellRadius = orbitRadiusAcc;
  }
  return astroData;
}

void AstroData::TreeComputeOrbitSpeed() {
  for (int i = 0; i < children.size(); ++i) {
    AstroData &child = children[i];
    child.orbitSpeed = sqrt(2);
    child.TreeComputeOrbitSpeed();
  }
}

void AstroData::SetProperties(float mass) {
  this->mass = mass;
  type = generator.GetAstroTypeFromMass(mass);
  name = nameAstroType[type];
  density = generator.GetRandomRensity(type);
  rocheRadius = radius * (1 + generator.config.radiusDistMultiplier);
  gravityWellRadius = rocheRadius * (1 + generator.config.radiusDistMultiplier);
  startOffsetOrbitAngleRadians = GetRandomValue(0.0f, PI * 2);
}

void AstroData::Load(json_object *jsonObject, const char *key) {}
void AstroData::Save(json_object *jsonObject, const char *key) const {}

} // namespace TP
