#ifndef TILED_ASTRO_INSTANCE_HPP
#define TILED_ASTRO_INSTANCE_HPP

#include "astro_instance.hpp"

namespace TP {
class TiledAstroInstance : public AstroInstance {
public:
  void Generate() override;
};
} // namespace TP

#endif