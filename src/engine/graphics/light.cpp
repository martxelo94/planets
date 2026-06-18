#include "light.hpp"
#include "engine/defines.hpp"
#include "shader.hpp"
#include <glad/gl.h>

namespace Engine {

#pragma region AMBIENT LIGHT
void AmbientLight::SetUniformLocations(const Shader &sh,
                                       const char *diffuseUniform) {
  _locations[0] = sh.GetUniformLocation(diffuseUniform);
}

void AmbientLight::SetUniforms() const { diffuse.SetUniformRGB(_locations[0]); }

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
void DirectionalLight::SetUniformLocations(const Shader &sh,
                                           const char *diffuseUniform,
                                           const char *specularUniform,
                                           const char *directionUniform) {
  _locations[0] = sh.GetUniformLocation(diffuseUniform);
  _locations[1] = sh.GetUniformLocation(specularUniform);
  _locations[2] = sh.GetUniformLocation(directionUniform);
}

void DirectionalLight::SetUniforms() const {
  diffuse.SetUniformRGB(_locations[0]);
  specular.SetUniformRGB(_locations[1]);
  glUniform3f(_locations[2], (GLfloat)direction.x, (GLfloat)direction.y,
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
void PointLight::SetUniformLocations(const Shader &sh,
                                     const char *diffuseUniform,
                                     const char *specularUniform,
                                     const char *positionUniform,
                                     const char *attenuationUniform) {
  _locations[0] = sh.GetUniformLocation(diffuseUniform);
  _locations[1] = sh.GetUniformLocation(specularUniform);
  _locations[2] = sh.GetUniformLocation(positionUniform);
  _locations[3] = sh.GetUniformLocation(attenuationUniform);
}

void PointLight::SetUniforms() const {
  diffuse.SetUniformRGB(_locations[0]);
  specular.SetUniformRGB(_locations[1]);
  glUniform3f(_locations[2], (GLfloat)position.x, (GLfloat)position.y,
              (GLfloat)position.z);
  glUniform3f(_locations[3], (GLfloat)attenuation.x, (GLfloat)attenuation.y,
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