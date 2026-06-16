#ifndef CAMERA_3D_HPP
#define CAMERA_3D_HPP

#include "engine/math/types.hpp"
#include "engine/core/json_utility.hpp"

namespace Engine{
    class Camera3D{
        public:
        vec3 position;
        vec3 target;
        vec3 up;
        float fovy;

        JSON_PARSE_DECL(Camera3D)
    };
}

#endif