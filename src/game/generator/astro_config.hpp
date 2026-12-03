#ifndef ASTRO_CONFIG_HPP
#define ASTRO_CONFIG_HPP

#include "engine/core/range.hpp"
#include "engine/math/noise.hpp"
#include "engine/core/json_utility.hpp"
#include "engine/graphics/color.hpp"
#include "engine/math/types.hpp"
#include "engine/graphics/color_gradient.hpp"
#include <vector>
#include <utility>

namespace Game {
struct AstroConfig {
    float massThreshold;                                 // limites de masa para elegir el tipo de astro
    Engine::Range<float> relativeOrbitingMassRatioRange; // Que masa relativa al astro hay en las orbitas
    Engine::Range<float> densityRange;                   // rangos de densidad de astros (kg/m3)
    Engine::Range<float> rotationSpeedRange;             // rangos rotacion en angulos por segundo
    Engine::Range<uint8_t> heightLayerRange;             // rango de layers de altura maximos para los tiles
    Engine::Range<Engine::vec2> textureScaleRange;
    Engine::Noise::ConfigRanges surfaceNoiseConfigRanges; // NoiseConfig para crear las superficies de los astros

    Engine::ColorGradient heightColors;

    int colorPower = 1;

    JSON_PARSE_DECL
};
} // namespace Game

#endif