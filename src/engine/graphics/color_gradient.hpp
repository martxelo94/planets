#ifndef COLOR_GRADIENT_HPP
#define COLOR_GRADIENT_HPP

#include "color.hpp"
#include "engine/core/json_utility.hpp"

#include <vector>

namespace Engine {
struct ColorGradient {
    using GradientValue = std::pair<float, Color32>;
    using Array = std::vector<GradientValue>;

private:
    Array _gradient;

public:
    inline size_t size() const { return _gradient.size(); }
    
    Color32 Get(float t) const;
    Color32 GetLow(float t) const;
    Color32 GetHigh(float t) const;
    void Add(float t, Color32 c);
    JSON_PARSE_DECL(ColorGradient)
};
} // namespace Engine

#endif