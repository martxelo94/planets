#ifndef MESH_3D_HPP
#define MESH_3D_HPP

#include "graphics/types.hpp"
#include "color.hpp"
#include "math/types.hpp"
#include "core/json_utility.hpp"
#include <array>
#include <vector>
namespace Engine {

struct Mesh3D {
    static const uint8_t MAX_BONE_INFLUENCES = 4;
    using VertexBoneWeights = std::array<float, MAX_BONE_INFLUENCES>;
    using VertexBoneIndices = std::array<TriangleIndexType, MAX_BONE_INFLUENCES>;

    std::vector<vec3> positions, normals, tangents, bitangents;
    std::vector<vec2> uvs;
    std::vector<Color32> colors;
    std::vector<VertexBoneWeights> boneWeights;
    std::vector<VertexBoneIndices> boneIndices;
    std::vector<TriangleIndexType> indices;

    bool Validate() const;
    void Add(const Mesh3D& other);

    JSON_PARSE_DECL

    JSON_FILE_IO_DECL

    static Mesh3D SphereSimple(const vec3 &center, float radius, uint16_t rings, uint16_t slices);
    static Mesh3D Sphere(const vec3 &center, float radius, uint16_t rings, uint16_t slices);
    static Mesh3D SphereCubemap(const vec3 &center, float radius, int subdivisions);
    // 3D quad in XY plane
    static Mesh3D Quad(const vec3 &center, const vec3 &normal, const vec2 &size, const ivec2 &subdivisions = {1,1});
    // 3D circle in XY plane
    static Mesh3D Circle(const vec3 &center, float radius, int slices);
    static Mesh3D Cube(const vec3 &center, const vec3 &size);
    // 24 vertices, each face 4 vertices
    static Mesh3D CubeFlat(const vec3 &center, const vec3 &size);
    static Mesh3D CubeMap(const vec3 &center, float size, const ivec2 &subdivisions = {1,1});
};
} // namespace Engine

#endif