#ifndef ASTRO_INSTANCE_HPP
#define ASTRO_INSTANCE_HPP

#include "astro_data.hpp"
#include <raylib.h>

namespace TP {

class AstroInstance {
public:
  Transform transform;
  Model model;
  const AstroData &data;

public:
  AstroInstance(const AstroData &data);

public:
  virtual void Generate() = 0;
  virtual void Draw() const;
};
} // namespace TP

#endif