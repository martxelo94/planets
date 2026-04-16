#ifndef STAR_SYSTEM_CONFIG_HPP
#define STAR_SYSTEM_CONFIG_HPP

#include "../astros/astro_type.hpp"
#include "../utility/animation_curve.hpp"
#include "../utility/json_utility.hpp"
#include <array>
#include <raymath.h>
#include <string>
#include <utility>
#include <vector>

namespace TP {
class StarSystemConfig {
public:
  AnimationCurve massDistribution;
  float radiusDistMultiplier = 1.0f;      // minimal distance for next orbit
  std::pair<int, int> astrosInOrbitRange; // Max additional astros sharing orbit

  int maxRecursionDepth = 0; // Depth of spawned sub systems (moons)
  std::array<std::pair<int, int>, AstroType::Count>
      childAstroCountRanges; // How many orbiting astros each astro type should
                             // have
  std::pair<float, float> mainAstroMassRange;

  std::string seed;

  float GetRandomMainAstroMassFromRange() const;
  float GetMassRatioFromMainAstroMassRange(float mass) const;
  std::vector<float> GetOrbitMassDistribution(int elementCount) const;
  int GetRandomAstroCountFromRange(AstroType type) const;

  JSON_PARSE_DECL(StarSystemConfig)
};
} // namespace TP

#endif