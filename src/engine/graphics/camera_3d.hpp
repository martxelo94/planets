#ifndef CAMERA_3D_HPP
#define CAMERA_3D_HPP

#include "engine/core/json_utility.hpp"
// #include "engine/core/range.hpp"
#include "engine/math/types.hpp"

namespace Engine {
struct Camera3D {

    enum : int8_t { NONE = -1,
                    PERSPECTIVE,
                    ORTHOGONAL };

    vec3 position = {};
    vec3 target = {0, 0, 1};
    vec3 up = {0, 1, 0};
    float fovy = 45.0f; // angle view degrees
    float near = 0.1f, far = 100.0f;
    // union {
    //   Range<float> range; // para que en el json quede bonito
    //   struct {
    //     float near, far;
    //   };
    // };

    mat4 View() const;
    mat4 PerspectiveProjection() const;
    mat4 OrthogonalProjection() const;
    vec3 ScreenToNdc(const vec2 &screenPos, float distanceFromCamera) const;
    vec3 NdcToWorld(const vec3 &ndcPos) const;
    vec3 ScreenToWorld(const vec2 &screenPos, float distanceFromCamera) const;

    JSON_PARSE_DECL(Camera3D)
};
} // namespace Engine

#endif