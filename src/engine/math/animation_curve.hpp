#ifndef ANIMATION_CURVE_HPP
#define ANIMATION_CURVE_HPP

#include "interpolation.hpp"

namespace Engine {

template <typename T>
struct KeyFrame {
    float time;
    T value;
};

template <typename T>
struct AnimationCurve {
    std::vector<KeyFrame<T>> frames;
    Interpolation::Method method = Interpolation::LINEAR;

    T Evaluate(float t) const;

    JSON_PARSE_DECL
};
} // namespace Engine
#endif