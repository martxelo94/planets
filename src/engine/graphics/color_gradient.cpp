#include "color_gradient.hpp"
#include <algorithm>

namespace Engine {

namespace {
bool CompareLowerBound(const ColorGradient::GradientValue &p, float v) {
    return p.first < v;
}
bool CompareUpperBound(float v, const ColorGradient::GradientValue &p) {
    return v < p.first;
}
bool CompareSort(const ColorGradient::GradientValue &l, const ColorGradient::GradientValue &r) {
    return l.first < r.first;
}
} // namespace

// Gets lower bound
ColorGradient::ColorType ColorGradient::Get(float t) const {
    Array::const_iterator it0 = std::lower_bound(_gradient.cbegin(), _gradient.cend(), t, CompareLowerBound);
    Array::const_iterator it1 = std::upper_bound(_gradient.cbegin(), _gradient.cend(), t, CompareUpperBound);
    if (it0 == it1) {
        it0 = std::clamp(it0, _gradient.cbegin(), std::prev(_gradient.cend()));
        return it0->second;
    }
    it0 = std::clamp(it0, _gradient.cbegin(), std::prev(_gradient.cend()));
    it1 = std::clamp(it1, _gradient.cbegin(), std::prev(_gradient.cend()));
    float range = it1->first - it0->first;
    t = (t - it0->first) / range;
    return glm::mix((ColorType::vec)it0->second, it1->second, t);
}

ColorGradient::ColorType ColorGradient::GetLower(float t) const {
    auto it = std::lower_bound(_gradient.cbegin(), _gradient.cend(), t, CompareLowerBound);
    if (t < it->first)
        it = std::prev(it);
    it = std::clamp(it, _gradient.begin(), std::prev(_gradient.end()));
    return it->second;
}

ColorGradient::ColorType ColorGradient::GetUpper(float t) const {
    // auto it = std::upper_bound(_gradient.cbegin(), _gradient.cend(), t, CompareUpperBound);
    auto it = std::lower_bound(_gradient.cbegin(), _gradient.cend(), t, CompareLowerBound);
    it = std::clamp(it, _gradient.begin(), std::prev(_gradient.end()));
    return it->second;
}

void ColorGradient::Add(float t, ColorType c) {
    Array::iterator matchIt = _gradient.end();
    for (Array::iterator it = _gradient.begin(); it != _gradient.end(); it++) {
        float f = it->first;
        if (f > t)
            break;
        if (f != t)
            continue;
        matchIt = it;
        break;
    }
    if (matchIt != _gradient.end()) {
        matchIt->second = c;
        return;
    }
    _gradient.emplace_back(std::make_pair(t, c));
    std::sort(_gradient.begin(), _gradient.end(), CompareSort);
}

Json::Value ColorGradient::ToJson() const {
    return JsonUtility::ToJson(_gradient);
}
void ColorGradient::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject, _gradient);
}

} // namespace Engine