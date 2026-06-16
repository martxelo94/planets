#ifndef TILED_ASTRO_INSTANCE_HPP
#define TILED_ASTRO_INSTANCE_HPP

#include "astro_instance.hpp"

namespace Game {
class TiledAstroInstance : public AstroInstance {
public:
  using AstroInstance::AstroInstance;
  void Generate() override;
};
} // namespace TP

#endif