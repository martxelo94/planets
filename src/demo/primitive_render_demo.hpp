#ifndef PRIMITIVE_RENDER_DEMO_HPP
#define PRIMITIVE_RENDER_DEMO_HPP

#include "editor/imgui_utility.hpp"
#include "engine/core/layer.hpp"
#include "engine/graphics/color.hpp"
#include "engine/graphics/mesh_buffer.hpp"
#include "engine/graphics/shader_program.hpp"
#include "engine/graphics/camera_3d.hpp"
#include "engine/core/json_utility.hpp"
#include "game/camera/first_person_camera_controller.hpp"

namespace Demo {
class PrimitiveRenderDemo : public Engine::Layer {

    Engine::Color32 backgroundColor = Engine::Color32::black;

    Engine::Camera3D camera;
    Game::FirstPersonCameraController cameraController = Game::FirstPersonCameraController(camera);

    Engine::ShaderProgram _basicShader2D;
    Engine::ShaderProgram _basicShader3D;
    Engine::MeshBuffer _basicShape2D;
    Engine::MeshBuffer _basicShape3D;

    std::array<Engine::MeshBuffer, 6> _cubes;
    std::array<Engine::MeshBuffer, 10> _sphereCubeMaps;

    std::vector<Engine::vec2> randomScreenPoints;
    std::vector<Engine::vec3> randomWorldPoints;

    void Init() override;

    void Free() override;

    void Update() override;

    void Draw() override;

    JSON_PARSE_DECL
    JSON_FILE_IO_DECL

#if DEBUG_MODE
    IMGUI_UTILITY_EDIT_DECL override;
#endif
};
} // namespace Demo

#endif