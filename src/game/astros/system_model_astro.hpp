#ifndef SYSTEM_MODEL_ASTRO_HPP
#define SYSTEM_MODEL_ASTRO_HPP

#include "untiled_astro_instance.hpp"

#include "engine/graphics/mesh_buffer.hpp"
#include "engine/math/types.hpp"
#include "engine/graphics/color.hpp"

#include <vector>

namespace Game {
class SystemModelAstro {
public:
    UntiledAstroInstance &instance;

    SystemModelAstro *parent = nullptr;
    std::vector<SystemModelAstro *> children; // DO NOT HAVE OWNERSHIP!

private:
    // Transform* parentTransform;
    // std::vector<Transform*> childrenTransform;

    // position relative to parent
    // float orbitRadius;

    // model attributes
    float _modelOrbitRadius = 0;
    float _modelBodySize = -1;
    float _modelBodySizeMiniaturized = -1;
    // float _currentModelBodySize = -1;
    // bool _isMiniaturized = false;

    uint32_t _treeLevel = 0; // -1: unlimited
                             // 0: no recursion
                             // 1-inf: tree levels

public:
    SystemModelAstro(UntiledAstroInstance &instance);
    ~SystemModelAstro();

    inline int GetLevel() const {
        assert(_treeLevel > 0); // 0 is not a valid value
        return _treeLevel;
    }

    void AddChild(SystemModelAstro &childSystemModelAstro);
    void SetTreeLevelRecursive(uint32_t currentLevel = 0);
    // void SetTransformParent(SystemModelAstro* parentTransform);
    // void CreateOrbitLine();
    void SetModelOrbitRadius(float orbitRadius);
    // void SetModelBodySize(float size);
    // void SetModelBodySizeMiniaturized(float size);
    // void SetBodySize();
    // void SetMiniaturized(bool isMiniaturized);
    Engine::Color32 GetOrbitColor(float orbitRadius);

    SystemModelAstro *GetChildWithSmallestModelBodySize() const;
    // void MakeCenterOfSystem();
    // void RepositionOrbits(float time);
    // bool CheckEveryAstroParentingCorrect();
    Engine::vec2 GetOrbitLocalPosition2D(float time) const;
    Engine::vec3 GetOrbitLocalPosition3D(float time) const;
    Engine::vec2 GetOrbitWorldPosition2D(float time) const;
    Engine::vec3 GetOrbitWorldPosition3D(float time) const;
    std::string GetTreePath() const;
    const SystemModelAstro *FindByPath(const std::string &path, size_t pathSearchPos = 0) const;
    const SystemModelAstro *FindChildByName(const std::string &name) const;

    // void DrawTree(int treeDepth) const;
    // void Draw(int treeDepth) const;

    void UpdateOrbitPosition(uint32_t treeDepth, float time, Engine::vec3 parentPos);
    void DrawChildrenOrbitLines() const;
    void DrawChildrenOrbitLines(uint32_t treeDepth) const;
    // void DrawOrbitLine(int treeDepth) const;
    // private:
    //     void DrawOrbitLine(const SystemModelAstro &astro) const;
};
} // namespace Game

#endif