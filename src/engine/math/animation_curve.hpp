#ifndef ANIMATION_CURVE_HPP
#define ANIMATION_CURVE_HPP

#include "interpolation.hpp"

namespace Engine {

template <typename T>
struct AnimationCurve {
    using KeyFrame = std::pair<float, T>;
    std::vector<KeyFrame> frames;
    Interpolation::Method method = Interpolation::LINEAR;

    int FindFrameIndexByTime(float t) const {
        int idx = 0;
        for (int i = 0; i < frames.size(); ++i) {
            if (frames[i].first > t)
                return idx;
            idx = i;
        }
        return idx;
    }

    T Evaluate(float t, int frameIdx) const {
        const KeyFrame &f0 = frames[glm::clamp(frameIdx - 1, 0, (int)frames.size() - 1)];
        const KeyFrame &f1 = frames[frameIdx];
        const KeyFrame &f2 = frames[glm::clamp(frameIdx + 1, 0, (int)frames.size() - 1)];
        const KeyFrame &f3 = frames[glm::clamp(frameIdx + 2, 0, (int)frames.size() - 1)];
        t = t - f1.first;
        switch (method) {
        case Interpolation::Method::BLOCK:
            return Interpolation::Block<T>(f1.second, f2.second, t);
        case Interpolation::Method::LINEAR:
            return Interpolation::Linear<T>(f1.second, f2.second, t);
        case Interpolation::Method::HERMITE:
            return Interpolation::Hermite<T>(f0.second, f1.second, f3.second, f2.second, t);
        case Interpolation::Method::CATMULL:
            return Interpolation::Catmull<T>(f0.second, f1.second, f2.second, f3.second, t);
        case Interpolation::Method::BEZIER:
            return Interpolation::Bezier<T>(f0.second, f1.second, f2.second, f3.second, t);
        }
        return T();
    }

    T Evaluate(float t) const {
        int idx = FindFrameIndexByTime(t);
        return Evaluate(t, idx);
    }
    // with Sanity Checks
    bool Evaluate(T &value, float t) const {
        switch (method) {
        case Interpolation::Method::BLOCK:
        case Interpolation::Method::LINEAR:
            if (frames.size() < 2)
                return false;
            break;
        case Interpolation::Method::HERMITE:
        case Interpolation::Method::CATMULL:
        case Interpolation::Method::BEZIER:
            if (frames.size() < 4)
                return false;
            break;
        }
        value = Evaluate(t);
        return true;
    }

    std::vector<T> Evaluate(uint8_t detailLevel) const {
    }

    Json::Value ToJson() const {
        Json::Value jsonObject = Json::Value(Json::objectValue);
        jsonObject[VAR_NAME(frames)] = JsonUtility::ToJson(frames);
        jsonObject[VAR_NAME(method)] = JsonUtility::ToJson(method);
        return jsonObject;
    }
    void FromJson(const Json::Value &jsonObject) {
        JsonUtility::FromJson(jsonObject[VAR_NAME(frames)], frames);
        JsonUtility::FromJson(jsonObject[VAR_NAME(method)], method);
    }
};
} // namespace Engine

#endif