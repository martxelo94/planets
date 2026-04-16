#include "astro_type.hpp"

namespace TP{
    const char *const nameAstroType[AstroType::Count] = {
        [AstroType::ROCKY_PLANET] = "ROCKY_PLANET",
        [AstroType::GAS_GIANT] = "GAS_GIANT",
        [AstroType::STAR] = "STAR"
    };
}