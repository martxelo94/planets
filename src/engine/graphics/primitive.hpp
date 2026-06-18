#ifndef PRIMITIVE_HPP
#define PRIMITIVE_HPP

#include "engine/math/types.hpp"
#include "mesh_buffer.hpp"
#include <vector>

namespace Engine {

struct Mesh;
namespace Math {
struct Plane;
}

class Primitive {
public:
  enum Type { NONE = -1, QUAD, CUBE, SPHERE, COUNT };

private:
  MeshBuffer _quad;
  MeshBuffer _cube;
  MeshBuffer _sphere;

public:
  Primitive();

  void DrawPoint(const vec3 &point);
  void DrawPoints(const std::vector<vec3> &points);
  void DrawQuad(const vec3 &pos, const vec3 &scale, const vec3 &faceDirection);
  void DrawCube(const vec3 &pos, const vec3 &scale, const vec3 &rotationAngles);
  void DrawSphere(const vec3 &pos, float radius);
  void DrawLine(const std::vector<vec3> &linePoints);
  void DrawGrid(const ivec2 &cells, float separation, Math::Plane plane);

  static Mesh CreateQuad();
  static Mesh CreateCube();
  static Mesh CreateSphere(uint16_t rings, uint16_t slices);
};
extern Primitive primitive;
} // namespace Engine

#endif