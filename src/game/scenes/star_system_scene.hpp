#ifndef STAR_SYSTEM_SCENE_HPP
#define STAR_SYSTEM_SCENE_HPP

#include "core/json_utility.hpp"
#include "engine/graphics/mesh_buffer.hpp"
#include "engine/graphics/camera_3d.hpp"
#include "engine/core/layer.hpp"
#include "engine/defines.hpp"
#include "engine/math/types.hpp"
#include "engine/graphics/light.hpp"
#include "engine/graphics/shader_program.hpp"
#include "engine/graphics/material.hpp"
#include "engine/graphics/mesh_buffer.hpp"

#include "game/astros/astro_data.hpp"
#include "game/astros/astro_instance_tree.hpp"
#include "game/camera/orbit_camera_controller.hpp"
#include "game/camera/first_person_camera_controller.hpp"
#include "graphics/texture_buffer.hpp"
#include "graphics/types.hpp"

#include <vector>

using namespace Engine;

namespace Game {

class StarSystemScene : public Engine::Layer {
    // using BigAstroInstanceType = std::conditional<sizeof(TiledAstroInstance) >= sizeof(UntiledAstroInstance), TiledAstroInstance, UntiledAstroInstance>::type;
    // const static uint32_t MAX_ASTRO_COUNT = 64;
    // std::array<BigAstroInstanceType, MAX_ASTRO_COUNT> astroInstances;
    // std::vector<AstroInstance> astroInstances;
    std::vector<AstroInstanceTree> astroInstanceTrees;
    // uint32_t astroCount = 0;
    // ASTROS
    AstroData astroData;
    // std::vector<TiledAstroInstance> tiledAstroInstances;
    // std::vector<UntiledAstroInstance> astroInstances;
    // std::vector<std::unique_ptr<AstroInstance>> astroInstances;
    // std::vector<AstroInstanceTree> astoInstanceTrees;
    // std::vector<mat4> astroModelTransforms;
    // AstroInstanceTree *mainAstro = nullptr;
    // std::vector<uint32_t> lightSourceAstroIndices; // index to astroInstances, astoInstanceTrees, astroModelTransforms
    // std::vector<PointLight> lights;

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

    // GRAPHICS
    typedef std::array<PointLight::ShaderProgramLocations, FORWARD_LIGHTNING_MAX_LIGHTS> ShaderLightLocsArray;
    struct {
        ShaderProgram program;
        int mvpLoc, mLoc;
        int viewPosLoc;
        int ambientColorLoc;
        int heightGradientTextureLoc;
        ShaderLightLocsArray lightsLocs;
        int lightCountLoc;
        int layerHeightCountLoc;
    } _rockyPlanetShader;
    struct {
        ShaderProgram program;
        int mvpLoc, mLoc;
        int viewPosLoc;
        int ambientColorLoc;
        Material::ShaderProgramLocations materialLocs;
        int heightTextureLoc;
        ShaderLightLocsArray lightsLocs;
        int lightCountLoc;
        int heightScaleLoc;
    } _gasGiantShader;
    struct {
        ShaderProgram program;
        int transformLoc, colorLoc;
    } _starShader;
    struct {
        ShaderProgram program;
        int transformLoc;
    } _skyboxShader;
    struct {
        Color32 backgroundColor = 0x000000ff;
        Color32 ambientColor = 0x888888ff;
        float astroHeightScale = 1.0f;
        Engine::MeshBuffer sphere;
        Engine::MeshBuffer flatCube;
        Engine::TextureBuffer skyboxCubemap;
        Engine::TextureBuffer DEBUG_texture;
    } graphics;

public:
    void Init() override;
    void Free() override;
    void Update() override;
    void Draw() override;
    EDITOR_GUI_DECL_OVERRIDE

private:
    void DrawAstros(const mat4 &vp) const;
    void DrawRockyPlanetAstros(const mat4 &vp) const;
    void DrawGasGiantAstros(const mat4 &vp) const;
    void DrawStarAstros(const mat4 &vp) const;
    void DrawSkybox(const mat4 &proj, const mat4 &view) const;
    // void CreateLights();
    // void UpdateLights(); // update on shader
    void SetLightsUniforms(const ShaderLightLocsArray &lightLocsArray, const int lightCountLoc) const;
    void UpdateCameraOrbit();
    void SelectFocusAstro();
    void FocusAstro(const AstroInstanceTree *systemModelAstro);
    void UpdateAstroModelTransforms();
    // void UpdateAstroModelTransforms(const AstroInstanceTree &astro);
    void Generate();
    AstroInstanceTree &GenerateAstroTree(const AstroData &data);
    // void SetAstroInstance(AstroInstance& instance);
    void Clear();
    // void DrawAstroTree(const AstroInstanceTree& astroModel) const;

public:
    JSON_PARSE_DECL
    JSON_FILE_IO_DECL
};
} // namespace Game

#endif