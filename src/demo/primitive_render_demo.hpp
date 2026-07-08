#ifndef PRIMITIVE_RENDER_DEMO_HPP
#define PRIMITIVE_RENDER_DEMO_HPP

#include "engine/core/scene.hpp"
#include "engine/graphics/mesh_buffer.hpp"
#include "engine/graphics/shader_program.hpp"

namespace Demo {
class PrimitiveRenderDemo : public Engine::Scene {

  Engine::ShaderProgram _basicShader2D;
  Engine::ShaderProgram _basicShader3D;
  Engine::MeshBuffer _basicShape2D;
  Engine::MeshBuffer _basicShape3D;

    void Init() override;

    void Free() override;

    void Update() override;

    void Draw() override;
};
} // namespace Demo

#endif