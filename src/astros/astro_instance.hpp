#ifndef ASTRO_INSTANCE_HPP
#define ASTRO_INSTANCE_HPP

#include <raylib.h>
#include "astro_data.hpp"

namespace TP{

    class AstroInstance{
        Transform transform;

        AstroData* data;
    };
}

#endif