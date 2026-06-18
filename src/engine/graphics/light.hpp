#ifndef LIGHT_HPP
#define LIGHT_HPP

#include "color.hpp"
#include "engine/math/types.hpp"
#include "engine/core/json_utility.hpp"

namespace Engine {
    struct Shader;

struct AmbientLight {
private:
  int _locations[1];

public:
  Color diffuse;

  void SetUniformLocations(const Shader& sh, const char* diffuseUniform);
  void SetUniforms() const;

  JSON_PARSE_DECL(AmbientLight)
};
struct DirectionalLight {
private:
  int _locations[3];

public:
  Color diffuse;
  Color specular;
  vec3 direction;

  void SetUniformLocations(const Shader& sh, const char* diffuseUniform, const char* specularUniform, const char* directionUniform);
  void SetUniforms() const;

  JSON_PARSE_DECL(DirectionalLight)
};
struct PointLight {
private:
  int _locations[4];

public:
  Color diffuse;
  Color specular;
  vec3 position;
  vec3 attenuation{0, 0, 1};

  void SetUniformLocations(const Shader& sh, const char* diffuseUniform, const char* specularUniform, const char* positionUniform, const char* attenuationUniform);
  void SetUniforms() const;

  JSON_PARSE_DECL(PointLight)
};
} // namespace Engine

#endif