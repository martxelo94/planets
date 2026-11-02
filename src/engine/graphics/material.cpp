#include "material.hpp"
#include "shader_program.hpp"

// #include <glad/gl.h>

namespace Engine {

void Material::Free() {
    diffuseTexture.Free();  // asserts
    normalsTexture.Free();  // asserts
    specularTexture.Free(); // asserts
}

void Material::SetUniforms(int diffuseTextureLoc, int normalsTextureLoc,
                           int specularTextureLoc, int diffuseColorLoc,
                           int specularColorLoc, int shininessLoc) const {
    glUniform1i(diffuseTextureLoc, 0);
    diffuseTexture.Bind(0);
    glUniform1i(normalsTextureLoc, 1);
    normalsTexture.Bind(1);
    glUniform1i(specularTextureLoc, 2);
    specularTexture.Bind(2);

    diffuseColor.SetUniformRGB(diffuseColorLoc);
    specularColor.SetUniformRGB(specularColorLoc);

    glUniform1f(shininessLoc, shininess);
}

void Material::SetUniforms(const ShaderProgramLocations &locs) const {
    SetUniforms(locs[0], locs[1], locs[2], locs[3], locs[4], locs[5]);
}

void Material::GetUniformLocations(const ShaderProgram &shaderProgram, int &diffuseTextureLoc, int &normalsTextureLoc,
                                   int &specularTextureLoc, int &diffuseColorLoc,
                                   int &specularColorLoc, int &shininessLoc) {
    diffuseTextureLoc = shaderProgram.GetUniformLocation("material.diffuseTexture");
    normalsTextureLoc = shaderProgram.GetUniformLocation("material.normalsTexture");
    specularTextureLoc = shaderProgram.GetUniformLocation("material.specularTexture");
    diffuseColorLoc = shaderProgram.GetUniformLocation("material.diffuse");
    specularColorLoc = shaderProgram.GetUniformLocation("material.specular");
    shininessLoc = shaderProgram.GetUniformLocation("material.shininess");
}

void Material::GetUniformLocations(const ShaderProgram &shaderProgram, ShaderProgramLocations &locs) {
    GetUniformLocations(shaderProgram, locs[0], locs[1], locs[2], locs[3], locs[4], locs[5]);
}
} // namespace Engine