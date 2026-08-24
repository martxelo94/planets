#ifndef MATERIAL_HPP
#define MATERIAL_HPP

#include "texture_buffer.hpp"
#include "color.hpp"

namespace Engine {

struct ShaderProgram;

struct Material {
    typedef std::array<int, 6> ShaderProgramLocations;

    // Puede o no tener ownership del buffer
    TextureBuffer diffuseTexture;
    TextureBuffer normalsTexture;
    TextureBuffer specularTexture;

    Color diffuseColor;
    Color specularColor;
    float shininess = 0.0f;

    void Free();    // opcional

    void SetUniforms(int diffuseTextureLoc, int normalsTextureLoc,
                     int specularTextureLoc, int diffuseColorLoc,
                     int specularColorLoc, int shininessLoc) const;
    void SetUniforms(const ShaderProgramLocations &locs) const;

    static void GetUniformLocations(const ShaderProgram &shaderProgram, int &diffuseTextureLoc, int &normalsTextureLoc,
                                    int &specularTextureLoc, int &diffuseColorLoc,
                                    int &specularColorLoc, int &shininessLoc);
    static void GetUniformLocations(const ShaderProgram &shaderProgram, ShaderProgramLocations &locs);
};
} // namespace Engine

#endif