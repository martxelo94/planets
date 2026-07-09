#ifndef STAR_SYSTEM_SCENE_HPP
#define STAR_SYSTEM_SCENE_HPP

#include "engine/graphics/mesh_buffer.hpp"
#include "game/astros/astro_data.hpp"
#include "game/astros/system_model_astro.hpp"
#include "game/astros/untiled_astro_instance.hpp"
#include "engine/graphics/camera_3d.hpp"
#include "game/camera/orbit_camera_controller.hpp"
#include "engine/core/scene.hpp"
#include "engine/defines.hpp"
#include "engine/math/types.hpp"
#include "engine/graphics/light.hpp"
#include "engine/graphics/shader_program.hpp"
#include "engine/graphics/material.hpp"

#include <vector>

namespace Game {

class StarSystemScene : public Engine::Scene {
    AstroData astroData;
    std::vector<UntiledAstroInstance> astroInstances;
    std::vector<SystemModelAstro> systemModelAstros;
    std::vector<mat4> astroModelTransforms;
    SystemModelAstro *mainAstro = nullptr;
    vec3 focusedAstroMovement = {0, 0, 0};
    const SystemModelAstro *prevFocusedAstro = nullptr;
    const SystemModelAstro *focusedAstro = nullptr;
    Camera3D camera;
    OrbitCameraController cameraController = OrbitCameraController(camera);
    float sizeLogaritmicScale = 10;
    float distanceLogaritmicScale = 10;

    std::vector<const UntiledAstroInstance *> lightSourceAstros;

    float modelOrbitRadiusMultiplier = 1;
    float modelMiniatureSizeRatio = 0.1f;
    int showOrbitDepth = 1;
    const static int SEED_MAX_LENGTH = 16;
    char seedBuffer[SEED_MAX_LENGTH] = {'\0'};
    std::string seed;

    // GRAPHICS
    struct {
        MeshBuffer sphereMeshBuffer;
        TextureBuffer diffuseTexture, normalTexture, specularTexture;
        Material globalMaterial; // TODO: material per astro
        Color backgroundColor = 0x000000ff;
        Color ambientColor = 0x888888ff;
        std::vector<PointLight> lights;
        ShaderProgram lightingShader;
        struct {
            int mvp, mv;
            int ambientColor;
            Material::ShaderProgramLocations material;
            std::array<PointLight::ShaderProgramLocations, 16> lights;
            int lightCount;
        } shaderLocs;
    } graphics;

public:
    void Init() override;
    void Free() override;
    void Update() override;
    void Draw() override;

private:
    void CreateLights(const SystemModelAstro &astro);
    void UpdateLights(); // update on shader
    void SetLightsUniforms() const;
    void UpdateCameraOrbit();
    void SelectFocusAstro();
    void FocusAstro(const SystemModelAstro *systemModelAstro);
    void UpdateAstroModelTransforms();
    void UpdateAstroModelTransforms(const SystemModelAstro &astro);
    void Generate();
    SystemModelAstro &GenerateAstroTree(const AstroData &data);
    void Clear();
    // void DrawAstroTree(const SystemModelAstro& astroModel) const;

public:
    JSON_FILE_IO_DECL(StarSystemScene)
};
} // namespace Game

#endif