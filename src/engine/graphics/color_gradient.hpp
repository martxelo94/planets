#ifndef COLOR_GRADIENT_HPP
#define COLOR_GRADIENT_HPP

#include "color.hpp"
#include "engine/core/json_utility.hpp"

#include <vector>

namespace Engine {
struct ColorGradient {
    using ColorType = Color32;
    using GradientValue = std::pair<float, ColorType>;
    using Array = std::vector<GradientValue>;

private:
    Array _gradient;

public:
    inline size_t size() const { return _gradient.size(); }
    
    ColorType Get(float t) const;
    ColorType GetLower(float t) const;
    ColorType GetUpper(float t) const;
    void Add(float t, ColorType c);
    JSON_PARSE_DECL(ColorGradient)
};
} // namespace Engine

#endif