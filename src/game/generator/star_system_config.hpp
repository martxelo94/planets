#ifndef STAR_SYSTEM_CONFIG_HPP
#define STAR_SYSTEM_CONFIG_HPP

#include "engine/core/json_utility.hpp"
#include "engine/core/range.hpp"
#include "engine/core/animation_curve.hpp"
#include "game/astros/astro_type.hpp"

#include <array>
#include <string>
#include <vector>

using namespace Engine;

namespace Game
{
  class StarSystemConfig
  {
  public:
    AnimationCurve massDistributionCurve;
    float radiusDistMultiplier = 1.0f; // minimal distance for next orbit
    // Range<int> astrosInOrbitRange;     // Max additional astros sharing orbit

    int maxRecursionDepth = 0; // Depth of spawned sub systems (moons)
    std::array<Range<int>, AstroType::Count>
        childAstroCountRanges; // How many orbiting astros each astro type should
                               // have
    Range<float> mainAstroMassRange;

    std::string seed;

    float GetRandomMainAstroMassFromRange() const;
    float GetMassRatioFromMainAstroMassRange(float mass) const;
    std::vector<float> GetOrbitMassDistribution(int elementCount) const;
    int GetRandomAstroCountFromRange(AstroType type) const;

    JSON_PARSE_DECL(StarSystemConfig)
  };
} // namespace TP
#endif