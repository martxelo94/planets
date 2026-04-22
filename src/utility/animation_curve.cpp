#include "animation_curve.hpp"

namespace TP
{

    float AnimationCurve::Evaluate(float t) const { return t; }
    
    void AnimationCurve::FromJson(json_object *jsonObject)
    {
        // TODO
    }
    json_object *AnimationCurve::ToJson() const
    {
        return json_object_new_object();
    }
} // namespace TP

JSON_PARSE_C_IMPL(TP::AnimationCurve)