#ifndef ASTRO_CONFIG_HPP
#define ASTRO_CONFIG_HPP

#include "engine/core/range.hpp"
#include "engine/math/noise.hpp"
#include "engine/core/json_utility.hpp"
#include "engine/graphics/color.hpp"
#include "engine/math/types.hpp"
#include <vector>
#include <utility>

namespace Game {
struct AstroConfig {
    float massThreshold;                  // limites de masa para elegir el tipo de astro
    Engine::Range<float> relativeOrbitingMassRatioRanges; // Que masa relativa al astro hay en las orbitas
    Engine::Range<float> densityRanges;                   // rangos de densidad de astros (kg/m3)
    Engine::Range<Engine::vec2> textureScaleRange;
    Engine::Noise::ConfigRanges surfaceNoiseConfigRanges; // NoiseConfig para crear las superficies de los astros
    
    std::vector<std::pair<float, Engine::Color32>> heightColors;

    Engine::Color32 GetHeightColor(float height) const;

    JSON_PARSE_DECL(AstroConfig)
};
} // namespace Game

#endif