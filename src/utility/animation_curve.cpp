#include "animation_curve.hpp"

namespace TP
{

    float AnimationCurve::Evaluate(float t) const { return t; }
} // namespace TP

void JsonUtility ::Load(json_object *jsonObject, TP ::AnimationCurve *object)
{
}
json_object *JsonUtility ::Save(const TP ::AnimationCurve &object)
{
    return json_object_new_object();
}