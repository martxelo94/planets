#ifndef UNTILED_ASTRO_INSTANCE_HPP
#define UNTILED_ASTRO_INSTANCE_HPP

#include "astro_instance.hpp"

namespace TP {
class UntiledAstroInstance : public AstroInstance {
public:
  void Generate() override;
};
} // namespace TP

#endif