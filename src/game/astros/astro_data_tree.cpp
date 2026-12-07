#include "astro_data_tree.hpp"
#include "game/generator/generator.hpp"
#include "game/physics/physics.hpp"
#include "engine/core/debug.hpp"

using namespace Engine;

namespace Game {

AstroDataTree AstroDataTree::Generate(float mass, int orbitDepth) {
    AstroDataTree astroDataTree;
    astroDataTree.data.SetProperties(mass);

    if (orbitDepth > 0 && mass > generator.minMassToHaveOrbits) {
        int orbitCount = generator.config.GetRandomAstroCountFromRange(astroDataTree.data.type);
        astroDataTree.children.reserve(orbitCount);
        std::vector<float> orbitMassRatios =
            generator.config.GetOrbitMassDistribution(orbitCount);
        float astroOrbitsMassRatio =
            generator.GetAstroConfig(astroDataTree.data.type).relativeOrbitingMassRatioRange.GetRandomValue();
        float massInAllOrbits = mass * astroOrbitsMassRatio;
        float orbitRadiusAcc = astroDataTree.data.rocheRadius;
        for (int i = 0; i < orbitCount; ++i) {
            float massInOrbit = orbitMassRatios[i] * massInAllOrbits;
            AstroDataTree orbitAstroDataTree = Generate(massInOrbit, orbitDepth - 1);
            float lastChildOrbitRadius =
                orbitAstroDataTree.children.empty()
                    ? orbitAstroDataTree.data.gravityWellRadius + orbitAstroDataTree.data.orbitRadius
                    : orbitAstroDataTree.children.back().data.gravityWellRadius +
                          orbitAstroDataTree.children.back().data.orbitRadius;
            orbitRadiusAcc += lastChildOrbitRadius;
            orbitAstroDataTree.data.orbitRadius = orbitRadiusAcc;
            orbitAstroDataTree.data.orbitSpeed = physics.ComputeEscapeSpeed(
                                                     astroDataTree.data.mass, 1.0f / orbitAstroDataTree.data.orbitRadius) /
                                                 orbitRadiusAcc;
            orbitRadiusAcc += lastChildOrbitRadius;
            astroDataTree.AddChild(std::move(orbitAstroDataTree));
        }
        assert(astroDataTree.data.gravityWellRadius >= astroDataTree.data.rocheRadius);
        astroDataTree.data.gravityWellRadius = orbitRadiusAcc;
    }
    return astroDataTree;
}
void AstroDataTree::AddChild(AstroDataTree &&astroDataTree) {
    astroDataTree.data.name = astroDataTree.GetChildName(children.size());
    astroDataTree.data.path = TextFormat("%s/%s", data.path.c_str(), astroDataTree.data.name.c_str());
    children.push_back(std::move(astroDataTree));
}

void AstroDataTree::AddChild(const AstroDataTree &astroDataTree) {
    AstroDataTree copy = astroDataTree;
    AddChild(std::move(copy));
}

const AstroData *AstroDataTree::FindByPath(const std::string &path,
                                           size_t pathSearchPos) const {
    size_t foundPos = path.find_first_of('/', pathSearchPos);
    size_t pathLength = path.size() - pathSearchPos;
    if (foundPos == std::string::npos) {
        if (pathLength == data.name.size() &&
            path.find(data.name, pathSearchPos) != std::string::npos)
            return &data;
        else
            return nullptr;
    }
    pathLength = foundPos - pathSearchPos;
    if (pathLength != data.name.size())
        return nullptr;
    if (path.find(data.name.c_str(), pathSearchPos, foundPos - pathSearchPos) ==
        std::string::npos)
        return nullptr;
    foundPos += 1;
    const AstroData *ad = nullptr;
    for (int i = 0; i < children.size(); ++i) {
        const AstroData *found = children[i].FindByPath(path, foundPos);
        if (found == nullptr)
            continue;
        ad = found;
        break;
    }
    return ad;
}

const std::string AstroDataTree::GetChildName(int childIndex) const {
    return data.name + (char)('A' + childIndex);
}

int AstroDataTree::GetTreeAstroCount() const {
    int count = 1; // itself
    for (int i = 0; i < children.size(); ++i)
        count += children[i].GetTreeAstroCount();
    return count;
}

#pragma region JSON

Json::Value AstroDataTree::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(data)] = JsonUtility::ToJson(data);
    jsonObject[VAR_NAME(children)] = JsonUtility::ToJson(children);
    return jsonObject;
}
void AstroDataTree::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(data)], data);
    JsonUtility::FromJson(jsonObject[VAR_NAME(children)], children);
}

#pragma endregion
} // namespace Game