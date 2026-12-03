#ifndef ASTRO_DATA_TREE_HPP
#define ASTRO_DATA_TREE_HPP

#include "astro_data.hpp"

namespace Game {
struct AstroDataTree {

    AstroData data;

    // Hierarchy
    std::vector<AstroDataTree> children; // Has ownership

    static AstroDataTree Generate(float mass, int orbitDepth);

    // void TreeComputeOrbitSpeed();
    void AddChild(AstroDataTree &&astroDataTree);
    void AddChild(const AstroDataTree &astroDataTree);
    const AstroData *FindByPath(const std::string &path, size_t pathSearchPos = 0) const;
    const std::string GetChildName(int childIndex) const;
    int GetTreeAstroCount() const;

    JSON_PARSE_DECL
};
} // namespace Game

#endif