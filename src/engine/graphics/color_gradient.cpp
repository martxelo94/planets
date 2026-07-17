#include "color_gradient.hpp"
#include <algorithm>

namespace Engine {

namespace {
bool CompareLowerBound(const ColorGradient::GradientValue &p, float v) {
    return p.first < v;
}
bool CompareUpperBound(float v, const ColorGradient::GradientValue &p) {
    return p.first < v;
}
bool CompareSort(const ColorGradient::GradientValue &l, const ColorGradient::GradientValue &r) {
    return l.first < r.first;
}
} // namespace

// Gets lower bound
Color32 ColorGradient::Get(float t) const {
    return GetLow(t);
}

Color32 ColorGradient::GetLow(float t) const {
    const auto it = std::lower_bound(_gradient.cbegin(), _gradient.cend(), t, CompareLowerBound);
    return it->second;
}

Color32 ColorGradient::GetHigh(float t) const {
    const auto it = std::upper_bound(_gradient.cbegin(), _gradient.cend(), t, CompareUpperBound);
    return it->second;
}

void ColorGradient::Add(float t, Color32 c) {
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