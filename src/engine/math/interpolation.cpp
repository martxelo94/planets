#include "interpolation.hpp"

namespace Engine {
const EnumNameMap nameInterpolationMethod = {
    {Interpolation::Method::BLOCK, "BLOCK"},
    {Interpolation::Method::LINEAR, "LINEAR"},
    {Interpolation::Method::HERMITE, "HERMITE"},
    {Interpolation::Method::CATMULL, "CATMULL"},
    {Interpolation::Method::BEZIER, "BEZIER"}};

ENUM_NAME_IMPL(Interpolation::Method, nameInterpolationMethod);
} // namespace Engine

namespace Engine::JsonUtility {
Json::Value ToJson(const Engine::Interpolation::Method &object) {
    Json::Value jsonObject = ToJson(static_cast<Engine::Interpolation::Method_UnderlyingType>(object));
    AddEnumNameAsComment(jsonObject, Engine::nameInterpolationMethod);
    return jsonObject;
}
void FromJson(const Json::Value &jsonObject, Engine::Interpolation::Method &object) {
    FromJson(jsonObject, reinterpret_cast<Engine::Interpolation::Method_UnderlyingType &>(object));
}
} // namespace Engine::JsonUtility
