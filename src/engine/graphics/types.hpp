#ifndef GRAPHICS_TYPES_HPP
#define GRAPHICS_TYPES_HPP

#include <cstdint>

namespace Engine {
#define MESH_IDX_TYPE GL_UNSIGNED_INT
#if MESH_IDX_TYPE == GL_UNSIGNED_INT
using TriangleIndexType = uint32_t;
#elif MESH_IDX_TYPE == GL_UNSIGNED_SHORT
using TriangleIndexType = uint16_t;
#elif MESH_IDX_TYPE == GL_UNSIGNED_BYTE
using TriangleIndexType = uint8_t;
#else
#error "MESH_IDX_TYPE" invalid GL_ type
#endif

#define UNIFORM_TRANSFORM "transform"     // generic transform matrix
#define UNIFORM_MVP "mvp"   // projection * view * model
#define UNIFORM_MV "mv"     // view * model
#define UNIFORM_MP "mp"     // projection * model
#define UNIFORM_M "m"        // model
#define UNIFORM_PROJECTION "proj"   // projection matrix
#define UNIFORM_AMBIENT_COLOR "ambientColor"
#define UNIFORM_COLOR "color"
#define UNIFORM_DIFFUSE_TEXTURE "diffuseTexture"

#define UNIFORM_BLOCK_CAMERA_MATRICES "CameraMatricesBlock"
#define UNIFORM_BLOCK_POINT_LIGHTS "PointLightsBlock"
#define UNIFORM_BLOCK_BINDING_CAMERA_MATRICES 0
#define UNIFORM_BLOCK_BINDING_POINT_LIGHTS 1

#define MAX_POINT_LIGHTS 16

} // namespace Engine

#endif