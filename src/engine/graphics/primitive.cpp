#include "primitive.hpp"
#include "mesh.hpp"
#include "engine/math/plane.hpp"

namespace Engine {

Primitive primitive;

void Primitive::DrawPoint(const vec3 &point) {
  // TODO: implement me
}

void Primitive::DrawPoints(const std::vector<vec3> &points) {
  // TODO: implement me
}

void Primitive::DrawQuad(const vec3 &pos, const vec3 &scale,
                         const vec3 &faceDirection) {
  // TODO: implement me
}

void Primitive::DrawCube(const vec3 &pos, const vec3 &scale,
                         const vec3 &rotationAngles) {
  // TODO: implement me
}

void Primitive::DrawSphere(const vec3 &pos, float radius) {
  // TODO: implement me
}

void Primitive::DrawLine(const std::vector<vec3> &linePoints) {
  // TODO: implement me
}

void Primitive::DrawGrid(const ivec2 &cells, float separation,
                         Math::Plane plane) {
  // TODO: implement me
}
} // namespace Engine