#ifndef SKYBOX_HPP
#define SKYBOX_HPP

#include "engine/graphics/shader_program.hpp"
#include "engine/graphics/mesh_buffer.hpp"
#include "engine/graphics/texture_buffer.hpp"

namespace Game {
class Skybox {
public:
    struct Material {
        Engine::ShaderProgram program;
        int transformLoc;
    };

private:
    Material material;
    Engine::MeshBuffer meshBuffer;
    Engine::TextureBuffer textureBuffer;

public:
    void Init(const std::array<const char *, TEXTURE_CUBEMAP_FACE_COUNT> &imageResources);
    void Free();
    void Draw(const Engine::mat4 &proj, const Engine::mat4 &view) const;
};
} // namespace Game

#endif