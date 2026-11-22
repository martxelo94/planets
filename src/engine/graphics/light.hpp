#ifndef LIGHT_HPP
#define LIGHT_HPP

#include "color.hpp"
#include "graphics/types.hpp"
#include "math/types.hpp"
#include "core/json_utility.hpp"

#include <array>

namespace Engine {

struct ShaderProgram;
struct UniformBuffer;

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

#pragma pack(push)
#pragma pack(16)
struct PointLight {
public:
    typedef std::array<PointLight, MAX_POINT_LIGHTS> Array;
    typedef std::array<int, 4> ShaderProgramLocations;

    Color color;               // 16 bytes
    vec3 position;             // 12 bytes
    float intensity;           // 4 bytes
    vec3 attenuation{0, 0, 0}; // 12 bytes
private:
    float DUMMY_4_byte_alignment;

public:
    void SetUniforms(int colorLoc, int positionLoc, int intensityLoc, int attenuationLoc) const;
    void SetUniforms(const ShaderProgramLocations &locs) const;
    static void GetUniformLocations(const ShaderProgram &shaderProgram, int &colorLoc, int &positionLoc, int &intensityLoc, int &attenuationLoc);
    static void GetUniformLocations(const ShaderProgram &shaderProgram, ShaderProgramLocations &locs);
    // with array of PointLight in shader
    static void GetUniformLocations(const ShaderProgram &shaderProgram, int index, int &colorLoc, int &positionLoc, int &intensityLoc, int &attenuationLoc);
    static void GetUniformLocations(const ShaderProgram &shaderProgram, int index, ShaderProgramLocations &locs);
    static void SetUniformBlock(const UniformBuffer &uniformBuffer, const Array &lightArray, const int lightCount);

    JSON_PARSE_DECL
};

struct PointLightsUniformBlock {
    PointLight::Array lights;
    int count = 0;
};
#pragma pack(pop)
} // namespace Engine

#endif