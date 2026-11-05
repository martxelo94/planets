#include "skybox.hpp"

#include "engine/graphics/shader.hpp"
#include "engine/core/file_system.hpp"
#include "engine/graphics/types.hpp"
#include "engine/graphics/utility.hpp"
#include "engine/graphics/shader_program.hpp"
#include "engine/graphics/mesh_3d.hpp"
#include "engine/graphics/texture.hpp"

using namespace Engine;

namespace Game {

void Skybox::Init(const std::array<const char *, TEXTURE_CUBEMAP_FACE_COUNT> &imageResources) {
    // SHADER MATERIAL
    {
        Shader shaders[2];
        shaders[0].Compile(ResourcesPath("shaders/glsl330/skybox.vs").c_str(), GL_VERTEX_SHADER);
        shaders[1].Compile(ResourcesPath("shaders/glsl330/skybox.fs").c_str(), GL_FRAGMENT_SHADER);
        material.program.Compile(shaders, 2);
        shaders[0].Free();
        shaders[1].Free();

        material.transformLoc = material.program.GetUniformLocation(UNIFORM_TRANSFORM);
        material.program.Use();
        SetUniform(material.program.GetUniformLocation("skybox"), 0);
        assert(material.program.Validate());
        ShaderProgram::Unuse();
    }
    // MESH
    {
        meshBuffer.Init(Mesh3D::CubeFlat({}, vec3(1.0f)));
    }
    // TEXTURE
    {
        std::array<Texture, TEXTURE_CUBEMAP_FACE_COUNT> skyboxTextures;
        skyboxTextures[0].FromFile(ResourcesPath(imageResources[0]).c_str());
        skyboxTextures[1].FromFile(ResourcesPath(imageResources[1]).c_str());
        skyboxTextures[2].FromFile(ResourcesPath(imageResources[2]).c_str());
        skyboxTextures[3].FromFile(ResourcesPath(imageResources[3]).c_str());
        skyboxTextures[4].FromFile(ResourcesPath(imageResources[4]).c_str());
        skyboxTextures[5].FromFile(ResourcesPath(imageResources[5]).c_str());
        textureBuffer.InitCubemap(skyboxTextures);
    }
}

void Skybox::Free() {
    textureBuffer.Free();
    meshBuffer.Free();
    material.program.Free();
}

void Skybox::Draw(const Engine::mat4 &proj, const Engine::mat4 &view) const {
    glDisable(GL_CULL_FACE);
    glFrontFace(GL_CW);
    glDepthMask(GL_FALSE);
    glDepthFunc(GL_LEQUAL);
    const mat4 transform = proj * mat4(mat3(view));
    material.program.Use();
    SetUniform(material.transformLoc, transform);
    textureBuffer.Bind(0);
    meshBuffer.Bind();
    meshBuffer.Draw();
    glFrontFace(GL_CCW);
    glDepthMask(GL_TRUE);
    glDepthFunc(GL_LESS);
    glEnable(GL_CULL_FACE);
}
} // namespace Game