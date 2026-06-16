#ifndef ASTRO_TYPE_HPP
#define ASTRO_TYPE_HPP

namespace Game{

    enum AstroType : unsigned char {
        ROCKY_PLANET = 0,
        GAS_GIANT,
        STAR,
        Count
    };
    extern const char *const nameAstroType[AstroType::Count];
}

#endif