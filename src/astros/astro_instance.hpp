#ifndef ASTRO_INSTANCE_HPP
#define ASTRO_INSTANCE_HPP

#include "astro_data.hpp"
#include <raylib.h>

namespace TP {

class AstroInstance {

public:
  Vector3 position = {0, 0, 0};
  Vector3 upAxis = {0, 1, 0};
  float rotation; // current angle rotation in radians

  const AstroData &data;

public:
  AstroInstance(const AstroData &data);

  Matrix GetTransform() const;

public:
  virtual void Generate() = 0;
  virtual void Draw() const = 0;
};
} // namespace TP

#endif