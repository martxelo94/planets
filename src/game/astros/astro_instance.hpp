#ifndef ASTRO_INSTANCE_HPP
#define ASTRO_INSTANCE_HPP

#include "astro_data.hpp"
#include "core/json_utility.hpp"
#include "game/generator/generator.hpp"
#include "game/astros/tile.hpp"
#include "game/astros/astro_materials.hpp"

#include "engine/math/types.hpp"
#include "engine/graphics/light.hpp"
#include "engine/graphics/shader_program.hpp"
#include "engine/graphics/mesh_buffer.hpp"
#include "engine/graphics/material.hpp"
#include "engine/graphics/texture_buffer.hpp"
#include "engine/graphics/camera_3d.hpp"
#include "engine/graphics/types.hpp"
#include "engine/editor/imgui_utility.hpp"
#include "engine/graphics/texture.hpp"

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
    Engine::PointLight light; // if Star
private:
    enum TileDataVBO : int8_t { NONE = -1,
                                NORMAL,
                                LAYER_HEIGHT,
                                COUNT };
    struct {
        GLuint vao = 0;                 // mesh object
        GLuint vbo[TileDataVBO::COUNT]; // tile data: height,color
        // GLuint positionsVBO;    // not owner
        GLuint ibo; // not owner
        GLuint indexCount = 0;
    } _tileBuffers;
    const Generator::PlanetData *planetData = nullptr;
    std::vector<Tile> tiles;
    uint8_t _maxLayerCount = 0;

#if DEBUG_MODE
    Engine::Texture diffuseTextureData;
    Engine::Texture normalsTextureData;
    Engine::Texture specularTextureData;
#endif

public:
    // textura noise procedimental

    // Engine::Material material;
    Engine::TextureBuffer diffuseTexture;
    Engine::TextureBuffer normalsTexture;
    Engine::TextureBuffer specularTexture;
    Engine::TextureBuffer heightTexture;

    Engine::Color32 diffuseColor;
    Engine::Color32 specularColor;
    float shininess;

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
    void BindTileMesh() const;
    void DrawTileMesh() const;

    inline uint8_t GetMaxLayerCount() const { return _maxLayerCount; }

public:
    virtual void Generate();

    // virtual void Draw() const;
    // void Draw(const Engine::Camera3D &camera) const;

private:
    void GenerateTexture();
    void GenerateTiles();
    void GenerateTileMeshBuffer();
    void CreateTileMesh(TriangleIndexType tileIdx, std::vector<vec3> &points, std::vector<TriangleIndexType> &indices);
    // void SetShaderProgram();
    // void SetMeshBuffer();

public:
    void DrawRockyPlanet(const AstroMaterials::TiledPlanet &material, const Engine::mat4 &vp) const;
    void SetUntiledShadedAstroUniforms(const AstroMaterials::UntiledShadedAstro &material, const Engine::mat4 &vp) const;
    void SetGlowingAstroUniforms(const AstroMaterials::GlowingAstro &material, const Engine::mat4 &vp) const;
    
    JSON_PARSE_DECL
    #if DEBUG_MODE
        IMGUI_UTILITY_EDIT_DECL;
    #endif
};
} // namespace Game

#endif