#ifndef ASTRO_INSTANCE_HPP
#define ASTRO_INSTANCE_HPP

#include <raylib.h>
#include "astro_data.hpp"

namespace TP{

    class AstroInstance{
        public:
        Transform transform;
        Model model;
        AstroData* data;
protected:
        virtual void SetAstroVisuals() = 0;
public:
        void Generate(AstroData* data);
        virtual void Draw() const;
    };
}

#endif