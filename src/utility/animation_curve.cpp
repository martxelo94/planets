#include "animation_curve.hpp"

namespace TP
{

    float AnimationCurve::Evaluate(float t) const { return t; }

    void AnimationCurve ::FromJson(const Json ::Value &jsonObject) {}
    Json ::Value AnimationCurve ::ToJson() const {
      Json ::Value jsonObject;
      return jsonObject;
    }
} // namespace TP
