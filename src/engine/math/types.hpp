#ifndef MATH_TYPES_HPP
#define MATH_TYPES_HPP

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/norm.hpp>
#include <glm/gtx/quaternion.hpp>
#include <glm/gtx/transform.hpp>
#include <glm/gtx/matrix_transform_2d.hpp>

namespace Engine {

using vec2 = glm::vec2;
using ivec2 = glm::ivec2;
using vec3 = glm::vec3;
using ivec3 = glm::ivec3;
using u8vec3 = glm::vec<3, uint8_t>;
using vec4 = glm::vec4;
using ivec4 = glm::ivec4;
using mat2 = glm::mat2;
using mat3 = glm::mat3;
using mat4 = glm::mat4;
using quat = glm::quat;

const vec2 vec2_zero = {0, 0};
const vec2 vec2_ones = {1, 1};
const vec3 vec3_zero = {0, 0, 0};
const vec3 vec3_ones = {1, 1, 1};

} // namespace Engine

#ifndef M_PI
#define M_PI glm::pi<float>() /* 3.14159265358979323846264338327950288  */
#endif

#endif