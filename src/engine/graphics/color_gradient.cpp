#include "color_gradient.hpp"
#include <algorithm>
#include <json/value.h>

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
    Array::const_iterator lowIt = GetLowerIterator(t);
    Array::const_iterator upIt = GetUpperIterator(t);
    if (lowIt == upIt)
        return lowIt->second;
    t = (t - lowIt->first) / (upIt->first - lowIt->first);
    return glm::mix((ColorType::vec)lowIt->second, upIt->second, t);
}

ColorGradient::ColorType ColorGradient::GetLower(float t) const {
    return GetLowerIterator(t)->second;
}

ColorGradient::ColorType ColorGradient::GetUpper(float t) const {
    return GetUpperIterator(t)->second;
}

ColorGradient::Array::const_iterator ColorGradient::GetLowerIterator(float t) const {
    Array::const_iterator it = std::lower_bound(_gradient.cbegin(), _gradient.cend(), t, CompareLowerBound);
    if (_gradient.cend() == it)
        return std::prev(_gradient.cend());
    if (it->first == t)
        return it;
    // if (it != _gradient.begin() && t < it->first)
    if (it > _gradient.cbegin())
        it = std::prev(it);
    // it = std::clamp(it, _gradient.begin(), std::prev(_gradient.end()));
    return it;
}
ColorGradient::Array::const_iterator ColorGradient::GetUpperIterator(float t) const {
    Array::const_iterator it = std::lower_bound(_gradient.cbegin(), _gradient.cend(), t, CompareLowerBound);
    if (_gradient.cend() == it)
        return std::prev(_gradient.cend());
    if (it->first == t)
        return it;
    if (t < it->first)
        return it;
    // if(it < std::prev(_gradient.cend()))
    //     return std::next(it);
    it = std::clamp(it, _gradient.cbegin(), std::prev(_gradient.cend()));
    return it;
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
    Json::Value jsonObject = JsonUtility::ToJson(_gradient);
    return jsonObject;
}
void ColorGradient::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject, _gradient);
}

} // namespace Engine