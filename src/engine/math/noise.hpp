#ifndef NOISE_HPP
#define NOISE_HPP

#include "types.hpp"
#include "engine/core/json_utility.hpp"
#include "engine/core/range.hpp"
#include <vector>

namespace Engine {
class Noise {
public:
    struct Config {
        float frequency;
        float lacunarity;
        float persistence;
        uint32_t octals;

        JSON_PARSE_DECL(Config)
    };

    struct ConfigRanges {
        Engine::Range<float> frequency;
        Engine::Range<float> lacunarity;
        Engine::Range<float> persistence;
        Engine::Range<uint32_t> octals;

        Config GetRandomValue() const;

        JSON_PARSE_DECL(ConfigRanges)
    };
    using Function2D = float (*)(const vec2 &, float);
    using Function3D = float (*)(const vec3 &, float);

    // noise methods
    static float Perlin2D(const vec2 &point, float freq);
    static float Perlin3D(const vec3 &point, float freq);
    static float Value2D(const vec2 &point, float freq);

    static float Noise2D(Function2D noiseMethod, const vec2 &point, float freq,
                         float lacunarity, float persistence, uint8_t oct);
    inline static float Noise2D(Function2D noiseMethod, const vec2 &point, const Config &config) {
        return Noise2D(noiseMethod, point, config.frequency, config.lacunarity, config.persistence, config.octals);
    }

    static float Noise3D(Function3D noiseMethod, const vec3 &point, float freq,
                         float lacunarity, float persistence, uint8_t oct);

    inline static float Noise3D(Function3D noiseMethod, const vec3 &point, const Config &config) {
        return Noise3D(noiseMethod, point, config.frequency, config.lacunarity, config.persistence, config.octals);
    }
    static std::vector<float> CreateDepthTexture(Function2D noiseMethod,
                                                 const ivec2 &size,
                                                 const vec2 &offset, float freq,
                                                 float lacunarity,
                                                 float persistence, uint8_t oct);
};
} // namespace Engine

#endif