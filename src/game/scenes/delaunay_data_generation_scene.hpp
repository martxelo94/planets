#ifndef DELAUNAY_DATA_GENERATION_SCENE_HPP
#define DELAUNAY_DATA_GENERATION_SCENE_HPP

#include "engine/core/layer.hpp"
#include "game/generator/point_sphere_simulation.hpp"
#include "game/generator/cube_sphere_generator.hpp"
#include "game/camera/orbit_camera_controller.hpp"
#include "game/astros/astro_instance.hpp"
#include "game/astros/astro_materials.hpp"
#include "game/astros/astro_data_tree.hpp"
#include "engine/graphics/camera_3d.hpp"
#include "engine/editor/imgui_utility.hpp"
#include "engine/graphics/mesh_buffer.hpp"
#include "engine/graphics/shader_program.hpp"

#include <memory>

namespace Game {

class DelaunayDataGenerationScene : public Engine::Layer {
public:
    enum Method : int { POINT_SPHERE_SIM,
                        CUBE_SPHERE };

private:
    Method method;
    CubeSphereGenerator cubeSphereGenerator;
    PointSphereSimulation pointSphereSimulation;
    Camera3D camera;
    OrbitCameraController cameraController = OrbitCameraController(camera);
    int currentPoints = -1;
    int minPoints;
    int maxPoints;
    int step = 1;
    bool startOnPlay = false;
    bool saveResults = true;
    bool repeatSimulationForFailedPoints = true;

    // Draw astro
    AstroDataTree astroDataTree;
    std::unique_ptr<AstroInstance> astroInstance;
    AstroMaterials::TiledPlanet astroMaterial;
    Engine::PointLight pointLight;

    // dibujar los puntos de cubeSphere (temporal)
    Engine::MeshBuffer cubeSphereMeshBuffer;
    struct {
        Engine::ShaderProgram program;
        int transformLoc;
    } uvShader;

#pragma region Scene
public:
    void Init() override;
    void Free() override;
    void Update() override;
    void Draw() override;

#pragma endregion

#pragma region METHODS
private:
    void StartToSimulateAll();
    void OnSimulateAllStop();
    void StartToSimulateCurrent();
    void OnSimulateCurrentStop();
    bool GeneratePlanetPointData();
    void RemakeAllTriangulations();

    void GenerateCubeSphere();
#pragma endregion
    JSON_PARSE_DECL
public:
    JSON_FILE_IO_DECL

#if DEBUG_MODE
    IMGUI_UTILITY_EDIT_DECL override;
#endif
};
} // namespace Game

#endif