#include "random.hpp"
#include <limits.h>
#include <raylib.h>

#define INV_INT_MAX static_cast<float>(1.0f / INT_MAX)
namespace TP {
float GetRandomValue01() { return GetRandomValue(0, INT_MAX) * INV_INT_MAX; }
float GetRandomValue(float min, float max) {
  return GetRandomValue01() * (max - min) + min;
}
} // namespace TP