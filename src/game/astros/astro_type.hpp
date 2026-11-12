#ifndef ASTRO_TYPE_HPP
#define ASTRO_TYPE_HPP

#include "types.hpp"
namespace Game {
typedef uint8_t AstroType_UnderlyingType;
enum AstroType : AstroType_UnderlyingType {
    ROCKY_PLANET = 0,
    GAS_GIANT,
    STAR,
    Count
};

ENUM_NAME_DECL(AstroType)

} // namespace Game

JSON_PARSE_OVERLOAD_DECL(Game::AstroType)

#endif