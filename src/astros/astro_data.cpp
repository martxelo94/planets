#include <cassert>
#include <raylib.h>
#include "../utility/random.hpp"
#include "../definitions.h"
#include "../generator/generator.hpp"
#include "../physics/physics.hpp"
#include "astro_data.hpp"
#include "astro_type.hpp"

namespace TP
{

  AstroData AstroData::Generate(float mass, int orbitDepth,
                                AstroData *parentAstroData, int childIndex)
  {
    AstroData astroData;
    astroData.SetProperties(mass);
    if (childIndex >= 0)
      astroData.name += (char)('A' + childIndex);
    astroData.path = parentAstroData == nullptr
                         ? astroData.name
                         : TextFormat("%s/%s", parentAstroData->path.c_str(),
                                      astroData.name.c_str());

    if (orbitDepth > 0 && mass > generator.minMassToHaveOrbits)
    {
      int orbitCount =
          generator.config.GetRandomAstroCountFromRange(astroData.type);
      astroData.children.reserve(orbitCount);
      std::vector<float> orbitMassRatios =
          generator.config.GetOrbitMassDistribution(orbitCount);
      float astroOrbitsMassRatio =
          generator.GetRandomRelativeOrbitingMassRatio(astroData.type);
      float massInAllOrbits = mass * astroOrbitsMassRatio;
      float orbitRadiusAcc = astroData.rocheRadius;
      for (int i = 0; i < orbitCount; ++i)
      {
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

  void AstroData::TreeComputeOrbitSpeed()
  {
    for (int i = 0; i < children.size(); ++i)
    {
      AstroData &child = children[i];
      child.orbitSpeed =
          physics.ComputeEscapeSpeed(mass, 1.0f / child.orbitRadius);
      child.TreeComputeOrbitSpeed();
    }
  }

  void AstroData::SetProperties(float mass)
  {
    this->mass = mass;
    type = generator.GetAstroTypeFromMass(mass);
    name = nameAstroType[type];
    density = generator.GetRandomDensity(type);
    rocheRadius = radius * (1 + generator.config.radiusDistMultiplier);
    gravityWellRadius = rocheRadius * (1 + generator.config.radiusDistMultiplier);
    startOffsetOrbitAngleRadians = GetRandomValue(0.0f, PI * 2);
  }

} // namespace TP

void JsonUtility ::Load(json_object *jsonObject, TP ::AstroData *object)
{
  Load(jsonObject, VAR_NAME(name), &object->name);
  Load(jsonObject, VAR_NAME(nameAlias), &object->nameAlias);
  Load(jsonObject, VAR_NAME(path), &object->path);
  Load(jsonObject, VAR_NAME(type), (int *)&object->type);
  Load(jsonObject, VAR_NAME(mass), &object->mass);
  Load(jsonObject, VAR_NAME(density), &object->density);
  Load(jsonObject, VAR_NAME(radius), &object->radius);
  Load(jsonObject, VAR_NAME(orbitRadius), &object->orbitRadius);
  Load(jsonObject, VAR_NAME(rocheRadius), &object->rocheRadius);
  Load(jsonObject, VAR_NAME(gravityWellRadius), &object->gravityWellRadius);
  Load(jsonObject, VAR_NAME(startOffsetOrbitAngleRadians),
       &object->startOffsetOrbitAngleRadians);
  Load(jsonObject, VAR_NAME(orbitSpeed), &object->orbitSpeed);
  Load(jsonObject, VAR_NAME(rotationSpeed), &object->rotationSpeed);
}
json_object *JsonUtility ::Save(const TP ::AstroData &object)
{
  json_object *jsonObject = json_object_new_object();
  Save(jsonObject, VAR_NAME(name), object.name);
  Save(jsonObject, VAR_NAME(nameAlias), object.nameAlias);
  Save(jsonObject, VAR_NAME(path), object.path);
  Save(jsonObject, VAR_NAME(type), (int)object.type);
  Save(jsonObject, VAR_NAME(mass), object.mass);
  Save(jsonObject, VAR_NAME(density), object.density);
  Save(jsonObject, VAR_NAME(radius), object.radius);
  Save(jsonObject, VAR_NAME(orbitRadius), object.orbitRadius);
  Save(jsonObject, VAR_NAME(rocheRadius), object.rocheRadius);
  Save(jsonObject, VAR_NAME(gravityWellRadius), object.gravityWellRadius);
  Save(jsonObject, VAR_NAME(startOffsetOrbitAngleRadians),
       object.startOffsetOrbitAngleRadians);
  Save(jsonObject, VAR_NAME(orbitSpeed), object.orbitSpeed);
  Save(jsonObject, VAR_NAME(rotationSpeed), object.rotationSpeed);
  return jsonObject;
}