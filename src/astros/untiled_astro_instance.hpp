#ifndef UNTILED_ASTRO_INSTANCE_HPP
#define UNTILED_ASTRO_INSTANCE_HPP

#include "astro_instance.hpp"
#include <raylib.h>

namespace TP {
class UntiledAstroInstance : public AstroInstance {
  Mesh mesh;
  Material material;

public:
  float size = 1.0f;

public:
  using AstroInstance::AstroInstance;
  void Generate() override;
  void Draw() const override;
};
} // namespace TP

#endif