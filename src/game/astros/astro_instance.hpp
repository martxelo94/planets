#ifndef ASTRO_INSTANCE_HPP
#define ASTRO_INSTANCE_HPP

#include "astro_data.hpp"
#include "engine/math/types.hpp"
#include "engine/graphics/light.hpp"
#include "engine/graphics/shader_program.hpp"
#include "engine/graphics/mesh_buffer.hpp"
#include "engine/graphics/material.hpp"
#include "engine/graphics/texture_buffer.hpp"

namespace Game {

class AstroInstance {
protected:
    Engine::mat4 modelTransform;

public:
    Engine::vec3 position = {0, 0, 0}; // world position
    Engine::vec3 upAxis = {0, 1, 0};
    float rotation = 0.0f; // current angle rotation in radians
    const AstroData &data;

    // graphics
    Engine::ShaderProgram shaderProgram; // not owner
    Engine::MeshBuffer meshBuffer;       // not owner
    Engine::PointLight light;            // if Star

    // textura noise procedimental
    Engine::Material material;
    Engine::TextureBuffer heightTexture;
    // *NOTA: las texturas precargadas prodrian substituirse por
    // shaders que dibujaran en tiempo real. Esto haria más eficiente
    // el dibujado para objetos pequeños y lejanos, pero crear el
    // algoritmo en un shader seria bastante complicado.
    // El shader tambien resolveria el problema de mapear texturas
    // sobre una esfera

public:
    AstroInstance(const AstroData &data);
    virtual ~AstroInstance();
    const Engine::mat4 &GetModelTransform() const;
    void ComputeModelTransform();

public:
    virtual void Generate();
    virtual void Draw() const;

private:
    void GenerateTexture();
    void SetShaderProgram();
    void SetMeshBuffer();
};
} // namespace Game

#endif