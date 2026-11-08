#ifndef ASTRO_TYPE_HPP
#define ASTRO_TYPE_HPP

#include "types.hpp"
namespace Game{

    enum AstroType : uint8_t {
        ROCKY_PLANET = 0,
        GAS_GIANT,
        STAR,
        Count
    };
    extern const Engine::EnumNameMap nameAstroType;
}

#endif