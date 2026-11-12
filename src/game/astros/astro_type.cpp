#include "astro_type.hpp"

namespace Game {
const Engine::EnumNameMap nameAstroType = {
    {ROCKY_PLANET, "ROCKY_PLANET"},
    {GAS_GIANT, "GAS_GIANT"},
    {STAR, "STAR"}};

ENUM_NAME_IMPL(AstroType, nameAstroType)

} // namespace Game

namespace Engine::JsonUtility {
Json::Value ToJson(const Game::AstroType &object) {
    Json::Value jsonObject = ToJson(static_cast<Game::AstroType_UnderlyingType>(object));
    AddEnumNameAsComment(jsonObject, Game::nameAstroType);
    return jsonObject;
}
void FromJson(const Json::Value &jsonObject, Game::AstroType &object) {
    FromJson(jsonObject, reinterpret_cast<Game::AstroType_UnderlyingType &>(object));
}
} // namespace Engine::JsonUtility