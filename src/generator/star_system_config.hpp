#ifndef STAR_SYSTEM_CONFIG_HPP
#define STAR_SYSTEM_CONFIG_HPP

#include "../utility/animation_curve.hpp"
#include "../astros/astro_type.hpp"
#include <raymath.h>
#include <utility>
#include <array>
#include <vector>
#include <string>
#include <json-c/json.h>

namespace TP{
    class StarSystemConfig{
        public:
        AnimationCurve massDistribution;
        float radiusDistMultiplier = 1.0f;  // minimal distance for next orbit
        std::pair<int, int> astrosInOrbitRange; // Max additional astros sharing orbit

        int maxRecursionDepth = 0;  // Depth of spawned sub systems (moons)
        std::array<std::pair<int, int>, AstroType::Count> childAstroCountRanges; // How many orbiting astros each astro type should have
        std::pair<float, float> mainAstroMassRange;

        std::string seed;

        float GetRandomMainAstroMassFromRange() const;
        float GetMassRatioFromMainAstroMassRange(float mass) const;
        std::vector<float> GetOrbitMassDistribution(int elementCount) const;

        static StarSystemConfig FromJson(json_object* jsonObject);
        static json_object* ToJson(const StarSystemConfig& starSystemConfig);
    };
}

#endif