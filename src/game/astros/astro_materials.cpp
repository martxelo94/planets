#include "astro_materials.hpp"
#include "engine/graphics/shader.hpp"
#include "engine/graphics/utility.hpp"
#include "engine/core/file_system.hpp"
#include <glad/gl.h>

using namespace Engine;

namespace Game {

void AstroMaterials::TiledPlanet::Init() {
    Shader shaders[3];
    shaders[0].Compile(ResourcesPath("shaders/glsl330/tile_planet.vs").c_str(), GL_VERTEX_SHADER);
    shaders[1].Compile(ResourcesPath("shaders/glsl330/tile_planet.fs").c_str(), GL_FRAGMENT_SHADER);
    shaders[2].Compile(ResourcesPath("shaders/glsl330/tile_planet.gs").c_str(), GL_GEOMETRY_SHADER);
    program.Compile(shaders, 3);
    shaders[0].Free();
    shaders[1].Free();
    shaders[2].Free();
    mvpLoc = program.GetUniformLocation(UNIFORM_MVP);
    mLoc = program.GetUniformLocation(UNIFORM_M);
    viewPosLoc = program.GetUniformLocation("viewPos");
    ambientColorLoc = program.GetUniformLocation(UNIFORM_AMBIENT_COLOR);
    heightGradientTextureLoc = program.GetUniformLocation("heightGradientTexture");
    layerHeightCountLoc = program.GetUniformLocation("layerHeightCount");
    for (int i = 0; i < lightsLocs.size(); ++i)
        PointLight::GetUniformLocations(program, i, lightsLocs[i]);
    lightCountLoc = program.GetUniformLocation("lightCount");

    program.Use();
    SetUniform(heightGradientTextureLoc, 0);
    assert(program.Validate());
    ShaderProgram::Unuse();
}

void AstroMaterials::TiledPlanet::Free() {
    program.Free();
}

void AstroMaterials::UntiledShadedAstro::Init() {
    Shader shaders[2];
    shaders[0].Compile(ResourcesPath("shaders/glsl330/system_model_planet.vs").c_str(), GL_VERTEX_SHADER);
    shaders[1].Compile(ResourcesPath("shaders/glsl330/system_model_planet.fs").c_str(), GL_FRAGMENT_SHADER);
    program.Compile(shaders, 2);
    shaders[0].Free();
    shaders[1].Free();
    mvpLoc = program.GetUniformLocation(UNIFORM_MVP);
    mLoc = program.GetUniformLocation(UNIFORM_M);
    viewPosLoc = program.GetUniformLocation("viewPos");
    ambientColorLoc = program.GetUniformLocation(UNIFORM_AMBIENT_COLOR);
    diffuseTextureLoc = program.GetUniformLocation("diffuseTexture");
    normalsTextureLoc = program.GetUniformLocation("normalsTexture");
    specularTextureLoc = program.GetUniformLocation("specularTexture");
    heightTextureLoc = program.GetUniformLocation("heightTexture");
    diffuseColorLoc = program.GetUniformLocation("diffuseColor");
    specularColorLoc = program.GetUniformLocation("specularColor");
    for (int i = 0; i < lightsLocs.size(); ++i)
        PointLight::GetUniformLocations(program, i, lightsLocs[i]);
    lightCountLoc = program.GetUniformLocation("lightCount");
    heightScaleLoc = program.GetUniformLocation("heightScale");

    program.Use();
    SetUniform(diffuseTextureLoc, 0);
    SetUniform(normalsTextureLoc, 1);
    SetUniform(specularTextureLoc, 2);
    SetUniform(heightTextureLoc, 3);
    assert(program.Validate());
    ShaderProgram::Unuse();
}

void AstroMaterials::UntiledShadedAstro::Free() {
    program.Free();
}

void AstroMaterials::GlowingAstro::Init() {
    Shader shaders[2];
    shaders[0].Compile(ResourcesPath("shaders/glsl330/star.vs").c_str(), GL_VERTEX_SHADER);
    shaders[1].Compile(ResourcesPath("shaders/glsl330/star.fs").c_str(), GL_FRAGMENT_SHADER);
    program.Compile(shaders, 2);
    shaders[0].Free();
    shaders[1].Free();
    transformLoc = program.GetUniformLocation(UNIFORM_TRANSFORM);
    colorLoc = program.GetUniformLocation(UNIFORM_COLOR);
    intensityLoc = program.GetUniformLocation("intensity");
    colorPowerLoc = program.GetUniformLocation("colorPower");
    program.Use();
    SetUniform(program.GetUniformLocation("colorGradient"), 0);
    SetUniform(program.GetUniformLocation("heightMap"), 1);
    assert(program.Validate());
    ShaderProgram::Unuse();
}

void AstroMaterials::GlowingAstro::Free() {
    program.Free();
}
} // namespace Game