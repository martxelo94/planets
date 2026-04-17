#ifndef ANIMATION_CURVE_HPP
#define ANIMATION_CURVE_HPP

#include "json_utility.hpp"

namespace TP {
class AnimationCurve {
public:
  float Evaluate(float t) const;

};
} // namespace TP
JSON_PARSE_DECL(TP::AnimationCurve)

#endif