#ifndef LIGHT_HPP
#define LIGHT_HPP

#include "color.hpp"
#include "engine/math/types.hpp"
#include "engine/core/json_utility.hpp"

namespace Engine {

struct AmbientLight {
  Color diffuse;

  void SetUniforms(int diffuseLoc) const;

  JSON_PARSE_DECL(AmbientLight)
};
struct DirectionalLight {
  Color diffuse;
  Color specular;
  vec3 direction;

  void SetUniforms(int diffuseLoc, int specularLoc, int directionLoc) const;

  JSON_PARSE_DECL(DirectionalLight)
};
struct PointLight {
  Color diffuse;
  Color specular;
  vec3 position;
  vec3 attenuation{0, 0, 1};

  void SetUniforms(int diffuseLoc, int specularLoc, int positionLoc, int attenuationLoc) const;

  JSON_PARSE_DECL(PointLight)
};
} // namespace Engine

#endif