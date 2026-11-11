#ifndef ASTRO_MATERIALS_HPP
#define ASTRO_MATERIALS_HPP

#include "engine/graphics/shader_program.hpp"
#include "engine/graphics/light.hpp"
#include "engine/graphics/types.hpp"

namespace Game {
struct AstroMaterials {

    typedef std::array<Engine::PointLight::ShaderProgramLocations, FORWARD_LIGHTNING_MAX_LIGHTS> ShaderLightLocsArray;

    struct TiledPlanet {
        Engine::ShaderProgram program;
        int mvpLoc, mLoc;
        int viewPosLoc;
        int ambientColorLoc;
        int heightGradientTextureLoc;
        ShaderLightLocsArray lightsLocs;
        int lightCountLoc;
        int layerHeightCountLoc;

        void Init();
        void Free();
    };
    struct UntiledShadedAstro {
        Engine::ShaderProgram program;
        int mvpLoc, mLoc;
        int viewPosLoc;
        int ambientColorLoc;
        int diffuseTextureLoc, normalsTextureLoc, specularTextureLoc;
        int heightTextureLoc;
        int diffuseColorLoc, specularColorLoc;
        ShaderLightLocsArray lightsLocs;
        int lightCountLoc;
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