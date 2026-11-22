#include "light.hpp"
#include "shader_program.hpp"
#include "defines.hpp"
#include "core/debug.hpp"
#include "uniform_buffer.hpp"
// #include <glad/gl.h>

namespace Engine {

#pragma region AMBIENT LIGHT

void AmbientLight::SetUniforms(int diffuseLoc) const { diffuse.SetUniformRGB(diffuseLoc); }
void AmbientLight::SetUniforms(const ShaderProgramLocations &locs) const {
    SetUniforms(locs[0]);
}
void AmbientLight::GetUniformLocations(const ShaderProgram &shaderProgram, int &diffuseLoc) {
    diffuseLoc = shaderProgram.GetUniformLocation("diffuseColor");
}
void AmbientLight::GetUniformLocations(const ShaderProgram &shaderProgram, ShaderProgramLocations &locs) {
    GetUniformLocations(shaderProgram, locs[0]);
}

Json::Value AmbientLight::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(diffuse)] = JsonUtility::ToJson(diffuse);
    return jsonObject;
}
void AmbientLight::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(diffuse)], diffuse);
}

#pragma endregion

#pragma region DIRECTION LIGHT

void DirectionalLight::SetUniforms(int diffuseLoc, int specularLoc, int directionLoc) const {
    diffuse.SetUniformRGB(diffuseLoc);
    specular.SetUniformRGB(specularLoc);
    glUniform3f(directionLoc, (GLfloat)direction.x, (GLfloat)direction.y,
                (GLfloat)direction.z);
}
void DirectionalLight::SetUniforms(const ShaderProgramLocations &locs) const {
    SetUniforms(locs[0], locs[1], locs[2]);
}

void DirectionalLight::GetUniformLocations(const ShaderProgram &shaderProgram, int &diffuseLoc, int &specularLoc, int &directionLoc) {
    diffuseLoc = shaderProgram.GetUniformLocation("diffuseColor");
    specularLoc = shaderProgram.GetUniformLocation("specularColor");
    directionLoc = shaderProgram.GetUniformLocation("lightDirection");
}
void DirectionalLight::GetUniformLocations(const ShaderProgram &shaderProgram, ShaderProgramLocations &locs) {
    GetUniformLocations(shaderProgram, locs[0], locs[1], locs[2]);
}

Json::Value DirectionalLight::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(diffuse)] = JsonUtility::ToJson(diffuse);
    jsonObject[VAR_NAME(specular)] = JsonUtility::ToJson(specular);
    jsonObject[VAR_NAME(direction)] = JsonUtility::ToJson(direction);
    return jsonObject;
}
void DirectionalLight::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(diffuse)], diffuse);
    JsonUtility::FromJson(jsonObject[VAR_NAME(specular)], specular);
    JsonUtility::FromJson(jsonObject[VAR_NAME(direction)], direction);
}

#pragma endregion

#pragma region POINT LIGHT
void PointLight::SetUniforms(int colorLoc, int positionLoc, int intensityLoc, int attenuationLoc) const {
    color.SetUniformRGB(colorLoc);
    glUniform3f(positionLoc, (GLfloat)position.x, (GLfloat)position.y,
                (GLfloat)position.z);
    glUniform1f(intensityLoc, intensity);
    glUniform3f(attenuationLoc, (GLfloat)attenuation.x, (GLfloat)attenuation.y,
                (GLfloat)attenuation.z);
    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}
void PointLight::SetUniforms(const ShaderProgramLocations &locs) const {
    SetUniforms(locs[0], locs[1], locs[2], locs[3]);
}

void PointLight::GetUniformLocations(const ShaderProgram &shaderProgram, int &colorLoc, int &positionLoc,  int &intensityLoc,int &attenuationLoc) {
    GetUniformLocations(shaderProgram, 0, colorLoc, positionLoc, intensityLoc, attenuationLoc);
}
void PointLight::GetUniformLocations(const ShaderProgram &shaderProgram, ShaderProgramLocations &locs) {
    GetUniformLocations(shaderProgram, locs[0], locs[1], locs[2], locs[3]);
}
void PointLight::GetUniformLocations(const ShaderProgram &shaderProgram, int index, int &colorLoc, int &positionLoc, int &intensityLoc, int &attenuationLoc) {
    colorLoc = shaderProgram.GetUniformLocation(TextFormat("pointLights[%i].diffuse", index));
    positionLoc = shaderProgram.GetUniformLocation(TextFormat("pointLights[%i].position", index));
    intensityLoc = shaderProgram.GetUniformLocation(TextFormat("pointLights[%i].intensity", index));
    attenuationLoc = shaderProgram.GetUniformLocation(TextFormat("pointLights[%i].attenuation", index));
}
void PointLight::GetUniformLocations(const ShaderProgram &shaderProgram, int index, ShaderProgramLocations &locs) {
    GetUniformLocations(shaderProgram, index, locs[0], locs[1], locs[2], locs[3]);
}
void PointLight::SetUniformBlock(const UniformBuffer &uniformBuffer, const Array &lightArray, const int lightCount) {
    uniformBuffer.Set(lightArray.data(), sizeof(lightArray), 0);
}
Json::Value PointLight::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(diffuse)] = JsonUtility::ToJson(color);
    jsonObject[VAR_NAME(position)] = JsonUtility::ToJson(position);
    jsonObject[VAR_NAME(attenuation)] = JsonUtility::ToJson(attenuation);
    jsonObject[VAR_NAME(intensity)] = JsonUtility::ToJson(intensity);
    return jsonObject;
}
void PointLight::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(diffuse)], color);
    JsonUtility::FromJson(jsonObject[VAR_NAME(position)], position);
    JsonUtility::FromJson(jsonObject[VAR_NAME(attenuation)], attenuation);
    JsonUtility::FromJson(jsonObject[VAR_NAME(intensity)], intensity);
}
#pragma endregion

} // namespace Engine