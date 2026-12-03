#ifndef ASTRO_INSTANCE_TREE_HPP
#define ASTRO_INSTANCE_TREE_HPP

#include "astro_instance.hpp"
#include "astro_data_tree.hpp"

#include "engine/graphics/mesh_buffer.hpp"
#include "engine/math/types.hpp"
#include "engine/graphics/color.hpp"
#include "engine/editor/imgui_utility.hpp"

#include <vector>

namespace Game {
class AstroInstanceTree {
public:
    AstroInstance instance;

    AstroInstanceTree *parent = nullptr;
    std::vector<AstroInstanceTree *> children; // DO NOT HAVE OWNERSHIP!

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
    // AstroInstanceTree(AstroInstance &instance);
    AstroInstanceTree(const AstroDataTree &dataTree);
    ~AstroInstanceTree();

    inline int GetLevel() const {
        assert(_treeLevel > 0); // 0 is not a valid value
        return _treeLevel;
    }

    void AddChild(AstroInstanceTree &childSystemModelAstro);
    void SetTreeLevelRecursive(uint32_t currentLevel = 0);
    // void SetTransformParent(AstroInstanceTree* parentTransform);
    // void CreateOrbitLine();
    void SetModelOrbitRadius(float orbitRadius);
    // void SetModelBodySize(float size);
    // void SetModelBodySizeMiniaturized(float size);
    // void SetBodySize();
    // void SetMiniaturized(bool isMiniaturized);
    Engine::Color32 GetOrbitColor(float orbitRadius);

    AstroInstanceTree *GetChildWithSmallestModelBodySize() const;
    // void MakeCenterOfSystem();
    // void RepositionOrbits(float time);
    // bool CheckEveryAstroParentingCorrect();
    Engine::vec2 GetOrbitLocalPosition2D(float time) const;
    Engine::vec3 GetOrbitLocalPosition3D(float time) const;
    Engine::vec2 GetOrbitWorldPosition2D(float time) const;
    Engine::vec3 GetOrbitWorldPosition3D(float time) const;
    std::string GetTreePath() const;
    const AstroInstanceTree *FindByPath(const std::string &path, size_t pathSearchPos = 0) const;
    const AstroInstanceTree *FindChildByName(const std::string &name) const;

    // void DrawTree(int treeDepth) const;
    // void Draw(int treeDepth) const;

    void UpdateOrbitPosition(uint32_t treeDepth, float time, Engine::vec3 parentPos);
    void DrawChildrenOrbitLines() const;
    void DrawChildrenOrbitLines(uint32_t treeDepth) const;
    // void DrawOrbitLine(int treeDepth) const;
    // private:
    //     void DrawOrbitLine(const AstroInstanceTree &astro) const;

#if DEBUG_MODE
    IMGUI_UTILITY_EDIT_DECL;
#endif
};
} // namespace Game

#endif