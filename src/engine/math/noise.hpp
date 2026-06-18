#ifndef NOISE_HPP
#define NOISE_HPP

#include "types.hpp"
#include <vector>

namespace Engine {
class Noise {
public:
  using Function2D = float (*)(const vec2 &, float);
  using Function3D = float (*)(const vec3 &, float);

  // noise methods
  static float Perlin2D(const vec2 &point, float freq);
  static float Perlin3D(const vec3 &point, float freq);
  static float Value2D(const vec2 &point, float freq);

  static float Noise2D(Function2D noiseMethod, const vec2 &point, float freq,
                       float lacunarity, float persistence, uint8_t oct);
  static float Noise3D(Function3D noiseMethod, const vec3 &point, float freq,
                       float lacunarity, float persistence, uint8_t oct);

  static std::vector<float> CreateDepthTexture(Function2D noiseMethod,
                                               const ivec2 &size,
                                               const vec2 &offset, float freq,
                                               float lacunarity,
                                               float persistence, uint8_t oct);
};
} // namespace Engine

#endif