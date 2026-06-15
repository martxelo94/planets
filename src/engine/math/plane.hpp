#ifndef PLANE_HPP
#define PLANE_HPP

#include "types.hpp"

namespace Engine::Math{
    struct Plane{
        union{
            struct{
                vec3 normal;
                float dot;
            };
            vec4 equation;
        };

        Plane() = default;
        Plane(const vec3& normal, const vec3& point);
        Plane(const vec3& p0, const vec3& p1,const vec3& p2);

        vec3 Point() const;
        vec3 ProjectVector(const vec3& v) const;
        vec3 ProjectPoint(const vec3& p) const;
    };
}

#endif
