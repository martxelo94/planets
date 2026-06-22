#ifndef GENERATOR_HPP
#define GENERATOR_HPP

#include "engine/core/json_utility.hpp"
#include "engine/core/range.hpp"

#include "game/astros/astro_type.hpp"
#include "star_system_config.hpp"
#include <array>
#include <string>
#include "game/astros/astro_instance.hpp"

using namespace Engine;

namespace Game {
class Generator {
public:
  StarSystemConfig config;
  std::string configFilePath;
  std::array<Range<float>, AstroType::Count>
      astroRelativeOrbitingMassRatioRanges; // Que masa relativa al astro hay en
                                            // las orbitas
  std::array<Range<float>, AstroType::Count>
      densityRanges; // rangos de densidad de astros (kg/m3)
  std::array<float, AstroType::Count>
      astroMassThresholds; // limites de masa para elegir el tipo de astro
  float minMassToHaveOrbits = 0.0f;
  float lowOrbitRadiusMultiplier = 1.0f;
  float minOrbitableOffsetDistance = 0.0f;
  float orbitScale = 1.0f;
  float orbitSpeedMultiplier = 1.0f; // multiplica la velocidad de orbita

  float tileArea = 1.0f; // el area que idealmente ocupa una casilla

  void Init();
  void Free();

  float GetRandomRelativeOrbitingMassRatio(AstroType type) const;
  float GetRandomDensity(AstroType type) const;
  AstroType GetAstroTypeFromMass(float mass) const;

  float ComputeRadiusFromTileCount(int tileCount) const;
  int ComputeTileCountFromRadius(float radius) const;

  AstroInstance* CreateAstroInstance(AstroType type, const AstroData& data) const;

  JSON_FILE_IO_DECL(Generator)
};
extern Generator generator;
} // namespace TP

#endif