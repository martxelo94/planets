#include "light.hpp"
#include "engine/defines.hpp"
#include <glad/gl.h>

namespace Engine {

#pragma region AMBIENT LIGHT

void AmbientLight::SetUniforms(int diffuseLoc) const { diffuse.SetUniformRGB(diffuseLoc); }

Json::Value AmbientLight::ToJson() const {
  Json::Value jsonObject = Json::Value(Json::objectValue);
  jsonObject[VAR_NAME(diffuse)] = JsonUtility::ToJson(diffuse);
  return jsonObject;
}
void AmbientLight::FromJson(const Json::Value &jsonObject) {
  JsonUtility::FromJson(jsonObject[VAR_NAME(diffuse)], &diffuse);
}

#pragma endregion

#pragma region DIRECTION LIGHT

void DirectionalLight::SetUniforms(int diffuseLoc, int specularLoc, int directionLoc) const {
  diffuse.SetUniformRGB(diffuseLoc);
  specular.SetUniformRGB(specularLoc);
  glUniform3f(directionLoc, (GLfloat)direction.x, (GLfloat)direction.y,
              (GLfloat)direction.z);
}
Json::Value DirectionalLight::ToJson() const {
  Json::Value jsonObject = Json::Value(Json::objectValue);
  jsonObject[VAR_NAME(diffuse)] = JsonUtility::ToJson(diffuse);
  jsonObject[VAR_NAME(specular)] = JsonUtility::ToJson(specular);
  jsonObject[VAR_NAME(direction)] = JsonUtility::ToJson(direction);
  return jsonObject;
}
void DirectionalLight::FromJson(const Json::Value &jsonObject) {
  JsonUtility::FromJson(jsonObject[VAR_NAME(diffuse)], &diffuse);
  JsonUtility::FromJson(jsonObject[VAR_NAME(specular)], &specular);
  JsonUtility::FromJson(jsonObject[VAR_NAME(direction)], &direction);
}

#pragma endregion

#pragma region POINT LIGHT
void PointLight::SetUniforms(int diffuseLoc, int specularLoc, int positionLoc, int attenuationLoc) const {
  diffuse.SetUniformRGB(diffuseLoc);
  specular.SetUniformRGB(specularLoc);
  glUniform3f(positionLoc, (GLfloat)position.x, (GLfloat)position.y,
              (GLfloat)position.z);
  glUniform3f(attenuationLoc, (GLfloat)attenuation.x, (GLfloat)attenuation.y,
              (GLfloat)attenuation.z);
}
Json::Value PointLight::ToJson() const {
  Json::Value jsonObject = Json::Value(Json::objectValue);
  jsonObject[VAR_NAME(diffuse)] = JsonUtility::ToJson(diffuse);
  jsonObject[VAR_NAME(specular)] = JsonUtility::ToJson(specular);
  jsonObject[VAR_NAME(position)] = JsonUtility::ToJson(position);
  jsonObject[VAR_NAME(attenuation)] = JsonUtility::ToJson(attenuation);
  return jsonObject;
}
void PointLight::FromJson(const Json::Value &jsonObject) {
  JsonUtility::FromJson(jsonObject[VAR_NAME(diffuse)], &diffuse);
  JsonUtility::FromJson(jsonObject[VAR_NAME(specular)], &specular);
  JsonUtility::FromJson(jsonObject[VAR_NAME(position)], &position);
  JsonUtility::FromJson(jsonObject[VAR_NAME(attenuation)], &attenuation);
}
#pragma endregion

} // namespace Engine