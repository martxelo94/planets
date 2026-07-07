#if 0 && !NDEBUG

#include "game/astros/astro_data.hpp"
#include "game/generator/generator.hpp"
#include "engine/defines.hpp"
#include "engine/core/debug.hpp"
#include <CppUTest/TestHarness.h>
#include <CppUTest/UtestMacros.h>

using namespace Engine;
using namespace Game;

TEST_GROUP(AstroTestGroup){};

TEST(AstroTestGroup, TreeAstroCount) {
  Json::Value loadJson =
      JsonUtility::FromFile(ResourcesPath("json/AstroData.json").c_str());
  AstroData loadData;
  loadData.FromJson(loadJson);
  int astroCount = loadData.GetTreeAstroCount();
  CHECK_EQUAL(astroCount, 33);  // contado "a mano" del json
}

TEST(AstroTestGroup, FindByPathAstroData) {
  SetRandomSeed(0);
  float mass = generator.astroMassThresholds[AstroType::STAR];
  AstroData starData = AstroData::Generate(mass, 0);
  mass = generator.astroMassThresholds[AstroType::GAS_GIANT];
  AstroData gasGiantData = AstroData::Generate(mass, 0);
  mass = generator.astroMassThresholds[AstroType::ROCKY_PLANET];
  AstroData rockPlanetData = AstroData::Generate(mass, 0);
  gasGiantData.AddChild(rockPlanetData);
  starData.AddChild(gasGiantData);

  std::string starPath = nameAstroType[AstroType::STAR];
  std::string gasGiantPath = TextFormat("%s/%s", starPath.c_str(),
                                        gasGiantData.GetChildName(0).c_str());
  std::string planetPath = TextFormat("%s/%s", gasGiantPath.c_str(),
                                      rockPlanetData.GetChildName(0).c_str());

  const AstroData *foundStarData = starData.FindByPath(starPath);
  const AstroData *foundGasGiantData = starData.FindByPath(gasGiantPath);
  const AstroData *foundPlanetData = starData.FindByPath(planetPath);
  const AstroData *notFoundData = starData.FindByPath(planetPath + 'A');

  CHECK(foundStarData != nullptr);
  CHECK(foundGasGiantData != nullptr);
  CHECK(foundPlanetData != nullptr);
  CHECK(notFoundData == nullptr);

  CHECK_EQUAL(foundStarData->name, starData.name);
  CHECK_EQUAL(foundGasGiantData->name, gasGiantData.GetChildName(0));
  CHECK_EQUAL(foundPlanetData->name, rockPlanetData.GetChildName(0));
}
TEST(AstroTestGroup, CreateRandomAstroData) {
  SetRandomSeed(0);
  float mass = generator.astroMassThresholds[AstroType::STAR];
  AstroData starData = AstroData::Generate(mass, 0);
  CHECK_EQUAL(starData.type, AstroType::STAR);
  mass = generator.astroMassThresholds[AstroType::GAS_GIANT];
  AstroData gasGiantData = AstroData::Generate(mass, 0);
  CHECK_EQUAL(gasGiantData.type, AstroType::GAS_GIANT);
  mass = generator.astroMassThresholds[AstroType::ROCKY_PLANET];
  AstroData rockPlanetData = AstroData::Generate(mass, 0);
  CHECK_EQUAL(rockPlanetData.type, AstroType::ROCKY_PLANET);
}
TEST(AstroTestGroup, SaveLoadAstroDataJson) {
  SetRandomSeed(0);
  float mass = generator.config.mainAstroMassRange.end; // max mass
  AstroData saveData =
      AstroData::Generate(mass, generator.config.maxRecursionDepth);
  Json::Value saveJson = saveData.ToJson();
  JsonUtility::ToFile(ResourcesPath("json/AstroData.json").c_str(), saveJson);
  Json::Value loadJson =
      JsonUtility::FromFile(ResourcesPath("json/AstroData.json").c_str());
  AstroData loadData;
  loadData.FromJson(loadJson);

  CHECK_EQUAL(saveData.type, loadData.type);
  CHECK_EQUAL(saveData.name, loadData.name);
  CHECK_EQUAL(saveData.children.size(), loadData.children.size());
  CHECK_EQUAL(saveData.radius, loadData.radius);
}
#endif