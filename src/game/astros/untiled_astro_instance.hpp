#ifndef UNTILED_ASTRO_INSTANCE_HPP
#define UNTILED_ASTRO_INSTANCE_HPP

#include "astro_instance.hpp"

namespace Game {
class UntiledAstroInstance : public AstroInstance {
  // Mesh mesh;
  // Material material;

public:
  float size = 1.0f;

public:
  using AstroInstance::AstroInstance;
  void Generate() override;
  void Draw() const override;

  mat4 GetTransform() const;
};
} // namespace TP

#endif