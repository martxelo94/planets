#ifndef GRAPHICS_UTILITY_HPP
#define GRAPHICS_UTILITY_HPP

#include "engine/math/types.hpp"

namespace Engine{
    void SetUniform(int location, int i);
    void SetUniform(int location, const int *i, int count);
    void SetUniform(int location, float f);
    void SetUniform(int location, const float *f, int count);
    void SetUniform(int location, const vec3& v);
    void SetUniform(int location, const vec3* v, int count);
    void SetUniform(int location,const mat4& m);
    void SetUniform(int location, const mat4*m, int count);
}

#endif