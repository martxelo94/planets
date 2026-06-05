#include "animation_curve.hpp"

namespace TP
{

    float AnimationCurve::Evaluate(float t) const { return 1; }

    void AnimationCurve ::FromJson(const Json ::Value &jsonObject) {}
    Json ::Value AnimationCurve ::ToJson() const {
      Json ::Value jsonObject;
      return jsonObject;
    }
} // namespace TP
