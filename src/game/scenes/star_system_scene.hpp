#ifndef STAR_SYSTEM_SCENE_HPP
#define STAR_SYSTEM_SCENE_HPP

#include "engine/core/json_utility.hpp"
#include "engine/graphics/mesh_buffer.hpp"
#include "engine/graphics/camera_3d.hpp"
#include "engine/core/layer.hpp"
#include "engine/defines.hpp"
#include "engine/math/types.hpp"
#include "engine/graphics/light.hpp"
#include "engine/graphics/shader_program.hpp"
#include "engine/graphics/material.hpp"
#include "engine/graphics/mesh_buffer.hpp"
#include "engine/graphics/uniform_buffer.hpp"

#include "game/astros/astro_materials.hpp"
#include "game/astros/astro_data_tree.hpp"
#include "game/astros/astro_instance_tree.hpp"
#include "game/camera/orbit_camera_controller.hpp"
#include "game/camera/first_person_camera_controller.hpp"
#include "game/astros/skybox.hpp"
#include "graphics/texture_buffer.hpp"
#include "graphics/types.hpp"

#include <vector>

using namespace Engine;

namespace Game {

class StarSystemScene : public Engine::Layer {
    // ASTROS
    std::vector<AstroInstanceTree> astroInstanceTrees;
    AstroDataTree astroDataTree;

    // CAMERA
    vec3 focusedAstroMovement = {0, 0, 0};
    const AstroInstanceTree *prevFocusedAstro = nullptr;
    const AstroInstanceTree *focusedAstro = nullptr;
    enum : int { ORBIT_CAMERA,
                 FP_CAMERA } cameraType = FP_CAMERA;
    Camera3D camera;
    OrbitCameraController orbitCamera = OrbitCameraController(camera);
    FirstPersonCameraController firstPersonCamera = FirstPersonCameraController(camera);
    // SCENE SETTINGS
    float sizeLogaritmicScale = 10;
    float distanceLogaritmicScale = 10;
    float modelOrbitRadiusMultiplier = 1;
    float modelMiniatureSizeRatio = 0.1f;
    uint32_t showOrbitDepth = -1;
    const static int SEED_MAX_LENGTH = 16;
    char seedBuffer[SEED_MAX_LENGTH] = {'\0'};
    std::string seed;
    bool saveAstroData = false;

    // GRAPHICS
    typedef std::array<PointLight::ShaderProgramLocations, MAX_POINT_LIGHTS> ShaderLightLocsArray;

    AstroMaterials::TiledPlanet _rockyPlanetMaterial;
    AstroMaterials::UntiledShadedAstro _gasGiantMaterial;
    AstroMaterials::GlowingAstro _starMaterial;

    struct {
        Engine::UniformBuffer cameraUniformBuffer, pointLightsUniformBuffer;
        mat4 cameraMatrices[3];
        Color32 backgroundColor = 0x000000ff;
        Color32 ambientColor = 0x888888ff;
        float astroHeightScale = 1.0f;
        Engine::MeshBuffer sphere;
        // Engine::MeshBuffer flatCube;
        // Engine::TextureBuffer skyboxCubemap;
        Engine::TextureBuffer DEBUG_texture;
    } graphics;
    Skybox skybox;

public:
    void Init() override;
    void Free() override;
    void Update() override;
    void Draw() override;

private:
    // Drawing
    void DrawRockyPlanetAstros() const;
    void DrawGasGiantAstros() const;
    void DrawStarAstros(const mat4 &vp) const;
    void SetLightsUniforms() const;

    // Logic
    void UpdateCameraOrbit();
    void SelectFocusAstro();
    void FocusAstro(const AstroInstanceTree *systemModelAstro);
    void UpdateAstroModelTransforms();
    void SetupKeybinds() const;
    // Generation
    void Generate();
    AstroInstanceTree &CreateAstroTree(const AstroDataTree &dataTree);
    void Clear();

public:
    JSON_PARSE_DECL
    JSON_FILE_IO_DECL

#if DEBUG_MODE
    IMGUI_UTILITY_EDIT_DECL override;
#endif
};
} // namespace Game

#endif