#ifndef ASTRO_INSTANCE_HPP
#define ASTRO_INSTANCE_HPP

#include "astro_data.hpp"
#include "engine/math/types.hpp"

using namespace Engine;

namespace Game {

class AstroInstance {

public:
  vec3 position = {0, 0, 0};  // world position
  vec3 upAxis = {0, 1, 0};
  float rotation = 0.0f; // current angle rotation in radians

  const AstroData &data;

public:
  AstroInstance(const AstroData &data);

  mat4 GetTransform() const;

public:
  virtual void Generate() = 0;
  virtual void Draw() const = 0;
};
} // namespace TP

#endif