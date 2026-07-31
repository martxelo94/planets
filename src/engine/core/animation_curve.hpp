#ifndef ANIMATION_CURVE_HPP
#define ANIMATION_CURVE_HPP

#include "json_utility.hpp"

namespace Engine {
class AnimationCurve {
public:
  float Evaluate(float t) const;

  JSON_PARSE_DECL
};
} // namespace Engine
#endif