#include "animation_curve.hpp"

namespace Engine {

float AnimationCurve::Evaluate(float t) const { return 1; }

void AnimationCurve::FromJson(const Json::Value &jsonObject) {
  // TODO: Imprement me
}
Json::Value AnimationCurve::ToJson() const {
  Json::Value jsonObject;
  // TODO: Imprement me
  return jsonObject;
}
} // namespace Engine
