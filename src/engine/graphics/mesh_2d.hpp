#ifndef MESH_2D_HPP
#define MESH_2D_HPP

#include "engine/graphics/types.hpp"
#include "color.hpp"
#include "engine/math/types.hpp"
#include "engine/core/json_utility.hpp"
#include <array>
#include <vector>

namespace Engine{
    struct Mesh2D {
    static const uint8_t MAX_BONE_INFLUENCES = 4;
    using VertexBoneWeights = std::array<float, MAX_BONE_INFLUENCES>;
    using VertexBoneIndices = std::array<TriangleIndexType, MAX_BONE_INFLUENCES>;

    std::vector<vec2> positions;
    std::vector<vec2> uvs;
    std::vector<Color32> colors;
    std::vector<VertexBoneWeights> boneWeights;
    std::vector<VertexBoneIndices> boneIndices;
    std::vector<TriangleIndexType> indices;

    bool Validate() const;

    JSON_PARSE_DECL(Mesh2D)

    JSON_FILE_IO_DECL(Mesh2D)

    static Mesh2D Circle(const vec2 &center, float radius, uint16_t slices);
    static Mesh2D Quad(const vec2 &center, float width, float height);
    
};

}

#endif