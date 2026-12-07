#ifndef GENERATOR_HPP
#define GENERATOR_HPP

#include "star_system_config.hpp"
#include "astro_config.hpp"
#include "game/astros/astro_type.hpp"
// #include "game/astros/astro_instance.hpp"

#include "engine/core/game_system.hpp"
#include "engine/core/json_utility.hpp"
#include "engine/graphics/texture_buffer.hpp"
#include "engine/graphics/texture.hpp"

#include "engine/math/spherical_delaunay.hpp"

#include <array>
#include <string>

namespace Game {
class Generator : public Engine::GameSystem {
public:
    struct PlanetData {
        friend class Generator;

    private:
        int _references = 0;
        GLuint _pointsVBO = 0;
        GLuint _ibo = 0; // index buffer object

        Engine::Math::SphericalDelaunay::Data _delaunay;
        std::vector<Engine::vec3> _points;

    public:
        inline GLuint GetPointsVBO() const { return _pointsVBO; }
        inline GLuint GetIBO() const { return _ibo; }
        inline const Engine::Math::SphericalDelaunay::Data &GetDelaunayData() const { return _delaunay; }
        inline const std::vector<Engine::vec3> &GetPoints() const { return _points; }
        void FreeBuffers();
    };

private:
    std::map<uint32_t, PlanetData> planetData;

public:
    StarSystemConfig config;
    std::string configFilePath;

    float minMassToHaveOrbits = 0.0f;
    float lowOrbitRadiusMultiplier = 1.0f;
    float minOrbitableOffsetDistance = 0.0f;
    float orbitScale = 1.0f;
    float orbitSpeedMultiplier = 1.0f; // multiplica la velocidad de orbita

    float tileArea = 1.0f; // el area que idealmente ocupa una casilla

    float tilePlanetSlope = 1.0f;

private:
    std::array<std::string, AstroType::Count> astroConfigPaths;
    std::array<AstroConfig, AstroType::Count> astroConfigs;

    std::array<Engine::TextureBuffer, AstroType::Count> astroConfigHeightGradientTextureBuffers;

    std::vector<int> availablePlanetDataTileNumbers;
    const char *PLANET_DATA_FOLDER_FORMAT = "planet_data/%i/";

public:
    void Init() override final;
    void Free() override final;

    inline const AstroConfig &GetAstroConfig(AstroType type) const {
        return astroConfigs[type];
    }
    inline const Engine::TextureBuffer &GetAstroConfigColorGradientTextureBuffer(AstroType type) const {
        return astroConfigHeightGradientTextureBuffers[type];
    }
    AstroType GetAstroTypeFromMass(float mass) const;

    float ComputeRadiusFromTileCount(int tileCount) const;
    int ComputeTileCountFromRadius(float radius) const;

    // AstroInstance CreateAstroInstance(const AstroData &data) const;

    int GetClosestAvailableTileNumberFromRadius(float radius) const;
    std::string GetPlanetDataFolderPath(uint32_t pointCount) const;
    std::string GetPlanetDataTriangulationPath(uint32_t pointCount) const;
    std::string GetPlanetDataPointPath(uint32_t pointCount) const;

    const PlanetData &UsePlanetData(uint32_t tileCount);
    void UnusePlanetData(uint32_t tileCount);

private:
    void LoadPlanetData(uint32_t tileCount, PlanetData &pd) const;
    void LoadAstroConfigHeightGradientTextures();
    void ReloadGradientTexture(AstroType type);

private:
    JSON_PARSE_DECL
    JSON_FILE_IO_DECL

#if DEBUG_MODE
public:
    IMGUI_UTILITY_EDIT_DECL override;
#endif
};
extern Generator generator;
} // namespace Game

#endif