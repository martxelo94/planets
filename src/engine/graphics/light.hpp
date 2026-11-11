#ifndef LIGHT_HPP
#define LIGHT_HPP

#include "color.hpp"
#include "math/types.hpp"
#include "core/json_utility.hpp"

#include <array>

namespace Engine {

struct ShaderProgram;

struct AmbientLight {
    typedef std::array<int, 1> ShaderProgramLocations;

    Color diffuse;

    void SetUniforms(int diffuseLoc) const;
    void SetUniforms(const ShaderProgramLocations &locs) const;
    static void GetUniformLocations(const ShaderProgram &shaderProgram, int &diffuseLoc);
    static void GetUniformLocations(const ShaderProgram &shaderProgram, ShaderProgramLocations &locs);

    JSON_PARSE_DECL
};
struct DirectionalLight {
    typedef std::array<int, 3> ShaderProgramLocations;

    Color diffuse;
    Color specular;
    vec3 direction;

    void SetUniforms(int diffuseLoc, int specularLoc, int directionLoc) const;
    void SetUniforms(const ShaderProgramLocations &locs) const;
    static void GetUniformLocations(const ShaderProgram &shaderProgram, int &diffuseLoc, int &specularLoc, int &directionLoc);
    static void GetUniformLocations(const ShaderProgram &shaderProgram, ShaderProgramLocations &locs);

    JSON_PARSE_DECL
};
struct PointLight {
    typedef std::array<int, 5> ShaderProgramLocations;

    Color diffuse;
    Color specular;
    vec3 position;
    vec3 attenuation{0, 0, 0};
    float intensity;

    void SetUniforms(int diffuseLoc, int specularLoc, int positionLoc, int attenuationLoc, int intensityLoc) const;
    void SetUniforms(const ShaderProgramLocations &locs) const;
    static void GetUniformLocations(const ShaderProgram &shaderProgram, int &diffuseLoc, int &specularLoc, int &positionLoc, int &attenuationLoc, int& intensityLoc);
    static void GetUniformLocations(const ShaderProgram &shaderProgram, ShaderProgramLocations &locs);
    // with array of PointLight in shader
    static void GetUniformLocations(const ShaderProgram &shaderProgram, int index, int &diffuseLoc, int &specularLoc, int &positionLoc, int &attenuationLoc, int& intensityLoc);
    static void GetUniformLocations(const ShaderProgram &shaderProgram, int index, ShaderProgramLocations &locs);

    JSON_PARSE_DECL
};

} // namespace Engine

#endif