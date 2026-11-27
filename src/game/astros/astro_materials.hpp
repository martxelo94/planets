#ifndef ASTRO_MATERIALS_HPP
#define ASTRO_MATERIALS_HPP

#include "engine/graphics/shader_program.hpp"
#include "engine/graphics/light.hpp"
#include "engine/graphics/types.hpp"

namespace Game {
struct AstroMaterials {

    struct TiledPlanet {
        Engine::ShaderProgram program;
        int cameraBlockIndex, lightsBlockIndex;
        int mLoc;
        int viewPosLoc;
        int ambientColorLoc;
        int heightGradientTextureLoc;
        int layerHeightCountLoc;
        int slopeLoc;

        void Init();
        void Free();
    };
    struct UntiledShadedAstro {
        Engine::ShaderProgram program;
        int cameraBlockIndex, lightsBlockIndex;
        int mLoc;
        int viewPosLoc;
        int ambientColorLoc;
        int diffuseTextureLoc, normalsTextureLoc, specularTextureLoc;
        int heightTextureLoc;
        int diffuseColorLoc, specularColorLoc;
        int heightScaleLoc;

        void Init();
        void Free();
    };
    struct GlowingAstro {
        Engine::ShaderProgram program;
        int transformLoc, colorLoc, intensityLoc, colorPowerLoc;

        void Init();
        void Free();
    };
};
} // namespace Game

#endif