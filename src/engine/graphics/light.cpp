#include "light.hpp"
#include "shader_program.hpp"
#include "defines.hpp"
#include "core/debug.hpp"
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
void PointLight::SetUniforms(int diffuseLoc, int specularLoc, int positionLoc, int attenuationLoc, int intensityLoc) const {
    diffuse.SetUniformRGB(diffuseLoc);
    specular.SetUniformRGB(specularLoc);
    glUniform3f(positionLoc, (GLfloat)position.x, (GLfloat)position.y,
                (GLfloat)position.z);
    glUniform3f(attenuationLoc, (GLfloat)attenuation.x, (GLfloat)attenuation.y,
                (GLfloat)attenuation.z);
    glUniform1f(intensityLoc, intensity);
    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}
void PointLight::SetUniforms(const ShaderProgramLocations &locs) const {
    SetUniforms(locs[0], locs[1], locs[2], locs[3], locs[4]);
}

void PointLight::GetUniformLocations(const ShaderProgram &shaderProgram, int &diffuseLoc, int &specularLoc, int &positionLoc, int &attenuationLoc, int &intensityLoc) {
    GetUniformLocations(shaderProgram, 0, diffuseLoc, specularLoc, positionLoc, attenuationLoc, intensityLoc);
}
void PointLight::GetUniformLocations(const ShaderProgram &shaderProgram, ShaderProgramLocations &locs) {
    GetUniformLocations(shaderProgram, locs[0], locs[1], locs[2], locs[3], locs[4]);
}
void PointLight::GetUniformLocations(const ShaderProgram &shaderProgram, int index, int &diffuseLoc, int &specularLoc, int &positionLoc, int &attenuationLoc, int &intensityLoc) {
    diffuseLoc = shaderProgram.GetUniformLocation(TextFormat("pointLights[%i].diffuse", index));
    specularLoc = shaderProgram.GetUniformLocation(TextFormat("pointLights[%i].specular", index));
    positionLoc = shaderProgram.GetUniformLocation(TextFormat("pointLights[%i].position", index));
    attenuationLoc = shaderProgram.GetUniformLocation(TextFormat("pointLights[%i].attenuation", index));
    intensityLoc = shaderProgram.GetUniformLocation(TextFormat("pointLights[%i].intensity", index));
}
void PointLight::GetUniformLocations(const ShaderProgram &shaderProgram, int index, ShaderProgramLocations &locs) {
    GetUniformLocations(shaderProgram, index, locs[0], locs[1], locs[2], locs[3], locs[4]);
}
Json::Value PointLight::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(diffuse)] = JsonUtility::ToJson(diffuse);
    jsonObject[VAR_NAME(specular)] = JsonUtility::ToJson(specular);
    jsonObject[VAR_NAME(position)] = JsonUtility::ToJson(position);
    jsonObject[VAR_NAME(attenuation)] = JsonUtility::ToJson(attenuation);
    jsonObject[VAR_NAME(intensity)] = JsonUtility::ToJson(intensity);
    return jsonObject;
}
void PointLight::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(diffuse)], diffuse);
    JsonUtility::FromJson(jsonObject[VAR_NAME(specular)], specular);
    JsonUtility::FromJson(jsonObject[VAR_NAME(position)], position);
    JsonUtility::FromJson(jsonObject[VAR_NAME(attenuation)], attenuation);
    JsonUtility::FromJson(jsonObject[VAR_NAME(intensity)], intensity);
}
#pragma endregion

} // namespace Engine