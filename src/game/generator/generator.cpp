#include "generator.hpp"
#include "core/json_utility.hpp"
#include "engine/core/debug.hpp"
#include "engine/core/file_system.hpp"
#include "engine/defines.hpp"
#include "engine/math/geometry.hpp"
#include "engine/core/game_system_manager.hpp"
#include "engine/graphics/mesh_3d.hpp"

#include "game/astros/untiled_astro_instance.hpp"
#include "game/astros/tiled_astro_instance.hpp"

#include <cmath>

#define JSON_PATH "json/singleton/generator.json"

namespace Game {

Generator generator;
ADD_GAME_SYSTEM(generator)

void Generator::Init() {
    FromFile(ResourcesPath(JSON_PATH).c_str());

    std::vector<std::string> dirNames = GetDirectoryNames(ResourcesPath("planet_data").c_str());
    availablePlanetDataTileNumbers.reserve(dirNames.size());
    for (const auto &s : dirNames) {
        try {
            int n = std::stoi(s);
            availablePlanetDataTileNumbers.push_back(n);
        } catch (std::invalid_argument const &ex) {
            debug.error("Folder 'planet_data/%s': %s", s.c_str(), ex.what());
        } catch (std::out_of_range const &ex) {
            debug.error("Folder 'planet_data/%s': %s", s.c_str(), ex.what());
        }
    }
    bool isSorted = std::is_sorted(availablePlanetDataTileNumbers.cbegin(), availablePlanetDataTileNumbers.cend());
    assert(isSorted);
}
void Generator::Free() {
    ToFile(ResourcesPath(JSON_PATH).c_str());

    for (auto &p : planetData) {
        glDeleteBuffers(1, &p.second.pointsVBO);
    }
    planetData.clear();
}

EDITOR_GUI_IMPL(Generator, {EDITOR_GUI_COLLAPSING_HEADER(Generator)
                                EDITOR_GUI_JSON})

AstroType Generator::GetAstroTypeFromMass(float mass) const {
    AstroType type = (AstroType)0;
    for (int i = type + 1; i < AstroType::Count; ++i) {
        if (astroConfigs[i].massThreshold > mass)
            break;
        type = (AstroType)i;
    }
    return type;
}

float Generator::ComputeRadiusFromTileCount(int tileCount) const {
    return Math::ComputeSphereRadiusFromArea(tileCount * tileArea);
}
int Generator::ComputeTileCountFromRadius(float radius) const {
    return (int)(Math::ComputeSphereArea(radius) / (float)tileArea);
}
std::unique_ptr<AstroInstance> Generator::CreateAstroInstance(const AstroData &data) const {
    switch (data.type) {
    case AstroType::ROCKY_PLANET:
        return std::make_unique<TiledAstroInstance>(data);
    case AstroType::GAS_GIANT:
    case AstroType::STAR:
        return std::make_unique<UntiledAstroInstance>(data);
    default:
        break;
    };
    return nullptr;
}

int Generator::GetClosestAvailableTileNumberFromRadius(float radius) const {
    // https://stackoverflow.com/questions/8647635/elegant-way-to-find-closest-value-in-a-vector-from-above
    int tileCount = ComputeTileCountFromRadius(radius);
    const auto it = std::min_element(availablePlanetDataTileNumbers.cbegin(), availablePlanetDataTileNumbers.cend(),
                                     [&](int x, int y) -> bool {
                                         return std::abs(x - tileCount) < std::abs(y - tileCount);
                                     });
    return *it;
}
std::string Generator::GetPlanetDataFolderPath(uint32_t pointCount) const {
    return ResourcesPath() + TextFormat(PLANET_DATA_FOLDER_FORMAT, pointCount);
    ;
}
std::string Generator::GetPlanetDataTriangulationPath(uint32_t pointCount) const {
    return GetPlanetDataFolderPath(pointCount) + "triangulation.json";
}
std::string Generator::GetPlanetDataPointPath(uint32_t pointCount) const {
    return GetPlanetDataFolderPath(pointCount) + "points.json";
}
const Generator::PlanetData &Generator::UsePlanetData(uint32_t tileCount) {
    try {
        PlanetData &data = planetData.at(tileCount);
        data.references++;
        return data;
    } catch (std::out_of_range const &ex) {
        PlanetData data;
        LoadPlanetData(tileCount, data);
        planetData.emplace(tileCount, std::move(data));
    }
}
void Generator::UnusePlanetData(uint32_t tileCount) {
    try {
        PlanetData &data = planetData.at(tileCount);
        data.references--;
        if (data.references == 0) {
            glDeleteBuffers(1, &data.pointsVBO);
            planetData.erase(tileCount);
        }
    } catch (std::out_of_range const &ex) {
        debug.warning("[%s]: '%d' tile count PlanetData not found", __FUNCTION__, tileCount);
    }
}
void Generator::LoadPlanetData(uint32_t tileCount, PlanetData &pd) const {
    pd.references = 1;
    pd.delaunay.FromFile(GetPlanetDataTriangulationPath(tileCount).c_str());
    JsonUtility::FromJson(JsonUtility::FromFile(GetPlanetDataPointPath(tileCount).c_str()), pd.points);
    glGenBuffers(1, &pd.pointsVBO);
    glBindBuffer(GL_ARRAY_BUFFER, pd.pointsVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vec3) * pd.points.size(), pd.points.data(), GL_STATIC_DRAW);
    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}
#pragma region JSON
Json::Value Generator::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(config)] = JsonUtility::ToJson(config);
    jsonObject[VAR_NAME(minMassToHaveOrbits)] =
        JsonUtility::ToJson(minMassToHaveOrbits);
    jsonObject[VAR_NAME(lowOrbitRadiusMultiplier)] =
        JsonUtility::ToJson(lowOrbitRadiusMultiplier);
    jsonObject[VAR_NAME(minOrbitableOffsetDistance)] =
        JsonUtility::ToJson(minOrbitableOffsetDistance);
    jsonObject[VAR_NAME(orbitScale)] = JsonUtility::ToJson(orbitScale);
    jsonObject[VAR_NAME(orbitSpeedMultiplier)] =
        JsonUtility::ToJson(orbitSpeedMultiplier);
    jsonObject[VAR_NAME(tileArea)] = JsonUtility::ToJson(tileArea);
    jsonObject[VAR_NAME(astroConfigPaths)] = JsonUtility::ToJson(astroConfigPaths);
    return jsonObject;
}
void Generator::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(config)], config);

    JsonUtility::FromJson(jsonObject[VAR_NAME(minMassToHaveOrbits)],
                          minMassToHaveOrbits);
    JsonUtility::FromJson(jsonObject[VAR_NAME(lowOrbitRadiusMultiplier)],
                          lowOrbitRadiusMultiplier);
    JsonUtility::FromJson(jsonObject[VAR_NAME(minOrbitableOffsetDistance)],
                          minOrbitableOffsetDistance);
    JsonUtility::FromJson(jsonObject[VAR_NAME(orbitScale)], orbitScale);
    JsonUtility::FromJson(jsonObject[VAR_NAME(orbitSpeedMultiplier)],
                          orbitSpeedMultiplier);
    JsonUtility::FromJson(jsonObject[VAR_NAME(tileArea)], tileArea);
    JsonUtility::FromJson(jsonObject[VAR_NAME(astroConfigPaths)], astroConfigPaths);
}
bool Generator::ToFile(const char *path) const {
    Json::Value jsonObject = ToJson();
    for (int i = 0; i < astroConfigPaths.size(); ++i)
        JsonUtility::ToFile(ResourcesPath(astroConfigPaths[i]).c_str(), astroConfigs[i].ToJson());
    return JsonUtility::ToFile(path, jsonObject);
}
bool Generator::FromFile(const char *path) {
    Json::Value jsonObject = JsonUtility::FromFile(path);
    if (jsonObject.isNull())
        return false;
    FromJson(jsonObject);
    for (int i = 0; i < astroConfigPaths.size(); ++i)
        JsonUtility::FromJson(JsonUtility::FromFile(ResourcesPath(astroConfigPaths[i]).c_str()), astroConfigs[i]);
    return true;
}
#pragma endregion

} // namespace Game