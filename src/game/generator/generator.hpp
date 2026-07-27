#ifndef GENERATOR_HPP
#define GENERATOR_HPP

#include "star_system_config.hpp"
#include "astro_config.hpp"
#include "game/astros/astro_type.hpp"
#include "game/astros/astro_instance.hpp"

#include "engine/core/game_system.hpp"
#include "engine/core/json_utility.hpp"

#include <array>
#include <string>

namespace Game {
class Generator : public Engine::GameSystem {
public:
    StarSystemConfig config;
    std::string configFilePath;

    float minMassToHaveOrbits = 0.0f;
    float lowOrbitRadiusMultiplier = 1.0f;
    float minOrbitableOffsetDistance = 0.0f;
    float orbitScale = 1.0f;
    float orbitSpeedMultiplier = 1.0f; // multiplica la velocidad de orbita

    float tileArea = 1.0f; // el area que idealmente ocupa una casilla

    std::array<std::string, AstroType::Count> astroConfigPaths;
    std::array<AstroConfig, AstroType::Count> astroConfigs;

    void Init() override final;
    void Free() override final;
#if DEBUG_MODE
    void EditorGui() override final;
#endif

    inline const AstroConfig &GetAstroConfig(AstroType type) const {
        return astroConfigs[type];
    }
    AstroType GetAstroTypeFromMass(float mass) const;

    float ComputeRadiusFromTileCount(int tileCount) const;
    int ComputeTileCountFromRadius(float radius) const;

    AstroInstance *CreateAstroInstance(AstroType type, const AstroData &data) const;

private:
    JSON_PARSE_DECL(Generator)
    JSON_FILE_IO_DECL(Generator)
};
extern Generator generator;
} // namespace Game

#endif