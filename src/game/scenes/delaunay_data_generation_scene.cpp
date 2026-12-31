#include "delaunay_data_generation_scene.hpp"
#include "core/json_utility.hpp"
#include "game/generator/generator.hpp"
#include "game/defines.hpp"

#include "engine/core/debug.hpp"
#include "engine/core/file_system.hpp"
#include "engine/defines.hpp"
#include "engine/math/spherical_delaunay.hpp"
#include "engine/core/layer_manager.hpp"
#include "engine/graphics/primitive.hpp"
#include "engine/editor/utility.hpp"
#include "engine/math/geometry.hpp"
#include "engine/graphics/light.hpp"
#include "engine/graphics/utility.hpp"
#include "engine/graphics/mesh_3d.hpp"
#include "engine/graphics/shader.hpp"
#include "math/delaunay.hpp"

#include <functional>

#define JSON_PATH "json/scenes/delaunay_data_generation_scene.json"

// using namespace Engine;

namespace Game {
const Engine::EnumNameMap nameGeneratorType = {
    {DelaunayDataGenerationScene::Method::POINT_SPHERE_SIM, "POINT_SPHERE_SIM"},
    {DelaunayDataGenerationScene::Method::CUBE_SPHERE, "CUBE_SPHERE"}};

ENUM_NAME_IMPL(DelaunayDataGenerationScene::Method, nameGeneratorType)

} // namespace Game

namespace Engine::JsonUtility {
Json::Value ToJson(const Game::DelaunayDataGenerationScene::Method &object) {
    Json::Value jsonObject = ToJson(static_cast<int>(object));
    AddEnumNameAsComment(jsonObject, Game::nameGeneratorType);
    return jsonObject;
}
void FromJson(const Json::Value &jsonObject, Game::DelaunayDataGenerationScene::Method &object) {
    FromJson(jsonObject, reinterpret_cast<int &>(object));
}
} // namespace Engine::JsonUtility

namespace Game {
#pragma region SCENE

ADD_LAYER(DelaunayDataGenerationScene)

void DelaunayDataGenerationScene::Init() {

    // DEFAULT CAMERA
    camera.fovy = 45;
    camera.position = {0, 10, -10};
    camera.up = {0, 1, 0};

    FromFile(ResourcesPath(JSON_PATH).c_str());

    currentPoints = minPoints;

    pointSphereSimulation.Initialize();

    if (startOnPlay)
        StartToSimulateAll();

    astroMaterial.Init();
    {
        Shader shaders[2];
        shaders[0].Compile(ResourcesPath("shaders/glsl330/basic_texture_3d.vs").c_str(), GL_VERTEX_SHADER);
        shaders[1].Compile(ResourcesPath("shaders/glsl330/uv_color.fs").c_str(), GL_FRAGMENT_SHADER);
        uvShader.program.Compile(shaders, 2);
        shaders[0].Free();
        shaders[1].Free();
        uvShader.transformLoc = uvShader.program.GetUniformLocation(UNIFORM_TRANSFORM);
    }
}

void DelaunayDataGenerationScene::Free() {
    ToFile(ResourcesPath(JSON_PATH).c_str());
    astroMaterial.Free();

    if (cubeSphereMeshBuffer.IsValid())
        cubeSphereMeshBuffer.Free();

    uvShader.program.Free();
}

void DelaunayDataGenerationScene::Update() {
    pointSphereSimulation.Update();
    cameraController.Update();
    if (astroInstance) {
        astroInstance->UpdateRotation();
        astroInstance->ComputeModelTransform();
    }
}

void DelaunayDataGenerationScene::Draw() {
    const mat4 proj = camera.PerspectiveProjection();
    const mat4 view = camera.View();
    const mat4 vp = proj * view;
    primitive.SetViewProjection(vp);

    primitive.DrawSphere(pointLight.position, 1, pointLight.color);

    if (astroInstance) {
        astroMaterial.program.Use();
        Color32(vec4{0.3f, 0.3f, 0.3f, 1.f}).SetUniformRGB(astroMaterial.ambientColorLoc);
        SetUniform(astroMaterial.viewPosLoc, camera.position);
        astroInstance->DrawRockyPlanet(astroMaterial);
    } else
        pointSphereSimulation.Draw();

    if (cubeSphereMeshBuffer.IsValid()) {
        glPointSize(10);
        uvShader.program.Use();
        cubeSphereMeshBuffer.Bind();
        mat4 transform = vp;
        SetUniform(uvShader.transformLoc, transform);
        cubeSphereMeshBuffer.DrawArrays(GL_POINTS);
    }

    Editor::DrawEditorSceneElements(camera.position, view, VAR_NAME(DelaunayDataGenerationScene));
}

#pragma endregion

#pragma region METHODS
void DelaunayDataGenerationScene::StartToSimulateAll() {
    if (currentPoints > maxPoints) {
        debug.info("Simulation set (%i,%i) FINISHED", minPoints, maxPoints);
        return;
    }
    pointSphereSimulation.pointCount = currentPoints;
    pointSphereSimulation.onSimulationStop =
        std::bind(&DelaunayDataGenerationScene::OnSimulateAllStop, this);
    pointSphereSimulation.StartSimulation();
}
void DelaunayDataGenerationScene::OnSimulateAllStop() {
    pointSphereSimulation.onSimulationStop = nullptr;
    bool success = GeneratePlanetPointData();
    debug.info("Sphere triangulation with %i points finished. %s",
               pointSphereSimulation.pointCount, success ? "SUCCESS" : "FAILED");
    if (success || !repeatSimulationForFailedPoints)
        currentPoints += step;
    StartToSimulateAll();
}

void DelaunayDataGenerationScene::StartToSimulateCurrent() {
    pointSphereSimulation.pointCount = currentPoints;
    pointSphereSimulation.onSimulationStop =
        std::bind(&DelaunayDataGenerationScene::OnSimulateCurrentStop, this);
    pointSphereSimulation.StartSimulation();
}

void DelaunayDataGenerationScene::OnSimulateCurrentStop() {
    pointSphereSimulation.onSimulationStop = nullptr;
    bool success = GeneratePlanetPointData();
    debug.info("Sphere triangulation with %i points finished. %s",
               pointSphereSimulation.pointCount, success ? "SUCCESS" : "FAILED");
    if (!success && repeatSimulationForFailedPoints)
        StartToSimulateCurrent();
}

bool DelaunayDataGenerationScene::GeneratePlanetPointData() {
    if (saveResults)
        pointSphereSimulation.ToFile(generator.GetPlanetDataPointPath(pointSphereSimulation.pointCount).c_str());
    Math::SphericalDelaunay delaunay =
        Math::SphericalDelaunay(pointSphereSimulation.points);

    if (!delaunay.Incremental()) {
        debug.error("Failed Delaunay triangulation at %i points!",
                    pointSphereSimulation.pointCount);
        return false;
    }
    for (int i = 0; i < delaunay.GetData().edges.size(); ++i) {
        if (delaunay.GetData().edges[i].size() > MAX_TILE_NEIGHBORS) {
            debug.error("Triangulation with %i discarded: %i neighbors at point %i",
                        pointSphereSimulation.pointCount,
                        delaunay.GetData().edges[i].size(), i);
            return false;
        }
    }
    if (saveResults)
        delaunay.GetData().ToFile(generator.GetPlanetDataTriangulationPath(pointSphereSimulation.pointCount).c_str());
    // TODO: set debug planet to show final visuals
    return true;
}

void DelaunayDataGenerationScene::RemakeAllTriangulations() {
    for (int i = minPoints; i <= maxPoints; i += step) {
        bool success = pointSphereSimulation.FromFile(generator.GetPlanetDataPointPath(pointSphereSimulation.pointCount).c_str());
        if (success)
            continue;
        const std::vector<vec3> &points = pointSphereSimulation.points;
        Math::SphericalDelaunay delaunay = Math::SphericalDelaunay(points);
        if (delaunay.Incremental()) {
            debug.error("Failed Delaunay triangulation at %i points!", points.size());
            continue;
        }
        for (int j = 0; j < delaunay.GetData().edges.size(); ++j) {
            if (delaunay.GetData().edges[j].size() > MAX_TILE_NEIGHBORS) {
                debug.error("Triangulation with %i discarded: %i neighbors at point %i",
                            pointSphereSimulation.pointCount,
                            delaunay.GetData().edges[j].size(), j);
                continue;
            }
        }
        if (saveResults)
            delaunay.GetData().ToFile(generator.GetPlanetDataTriangulationPath(pointSphereSimulation.pointCount).c_str());
    }
}
void DelaunayDataGenerationScene::GenerateCubeSphere() {
    std::vector<vec3> points = cubeSphereGenerator.GeneratePoints();
    Math::Delaunay::AdjacencyArray edges = cubeSphereGenerator.GenerateEdges();
    Math::Delaunay::VectorIndexType triangleIndices = Math::Delaunay::MakeTrianglesFromEdges(edges);
    Mesh3D mesh;
    // generate uvs
    mesh.uvs = std::vector<vec2>(points.size());
    const uint16_t faceGridSize = cubeSphereGenerator.GetFaceGridSize();
    const size_t faceVtxCount = glm::pow(faceGridSize, 2);
    const float invFaceGridSize = 1.0f / float(faceGridSize);
    for (size_t face = 0; face < 6; ++face) {
        const size_t faceIdxOffset = face * faceVtxCount;
        for (size_t y = 0; y < faceGridSize; ++y) {
            const size_t rowIdx = faceIdxOffset + y * faceGridSize;
            const float v = float(y) * invFaceGridSize;
            for (size_t x = 0; x < faceGridSize; ++x) {
                const size_t idx = rowIdx + x;
                const float u = float(x) * invFaceGridSize;
                mesh.uvs[idx] = {u, v};
            }
        }
    }
    mesh.positions = std::move(points);
    mesh.indices = std::move(triangleIndices);
    if (cubeSphereMeshBuffer.IsValid())
        cubeSphereMeshBuffer.Free();
    cubeSphereMeshBuffer.Init(mesh);
}
#pragma endregion

#pragma region FILE IO

Json::Value DelaunayDataGenerationScene::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(method)] = JsonUtility::ToJson(method);
    jsonObject[VAR_NAME(cubeSphereGenerator)] = JsonUtility::ToJson(cubeSphereGenerator);
    jsonObject[VAR_NAME(pointSphereSimulation)] = JsonUtility::ToJson(pointSphereSimulation);
    jsonObject[VAR_NAME(camera)] = JsonUtility::ToJson(camera);
    jsonObject[VAR_NAME(cameraController)] = JsonUtility::ToJson(cameraController);
    jsonObject[VAR_NAME(minPoints)] = JsonUtility::ToJson(minPoints);
    jsonObject[VAR_NAME(maxPoints)] = JsonUtility::ToJson(maxPoints);
    jsonObject[VAR_NAME(step)] = JsonUtility::ToJson(step);
    jsonObject[VAR_NAME(saveResults)] = JsonUtility::ToJson(saveResults);
    jsonObject[VAR_NAME(repeatSimulationForFailedPoints)] = JsonUtility::ToJson(repeatSimulationForFailedPoints);

    jsonObject[VAR_NAME(astroDataTree)] = JsonUtility::ToJson(astroDataTree);
    jsonObject[VAR_NAME(pointLight)] = JsonUtility::ToJson(pointLight);
    return jsonObject;
}
void DelaunayDataGenerationScene::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(method)], method);
    JsonUtility::FromJson(jsonObject[VAR_NAME(cubeSphereGenerator)], cubeSphereGenerator);
    JsonUtility::FromJson(jsonObject[VAR_NAME(pointSphereSimulation)], pointSphereSimulation);
    JsonUtility::FromJson(jsonObject[VAR_NAME(camera)], camera);
    JsonUtility::FromJson(jsonObject[VAR_NAME(cameraController)],
                          cameraController);
    JsonUtility::FromJson(jsonObject[VAR_NAME(minPoints)], minPoints);
    JsonUtility::FromJson(jsonObject[VAR_NAME(maxPoints)], maxPoints);
    JsonUtility::FromJson(jsonObject[VAR_NAME(step)], step);
    JsonUtility::FromJson(jsonObject[VAR_NAME(saveResults)], saveResults);
    JsonUtility::FromJson(jsonObject[VAR_NAME(repeatSimulationForFailedPoints)],
                          repeatSimulationForFailedPoints);

    JsonUtility::FromJson(jsonObject[VAR_NAME(astroDataTree)], astroDataTree);
    JsonUtility::FromJson(jsonObject[VAR_NAME(pointLight)], pointLight);
}

bool DelaunayDataGenerationScene::ToFile(const char *path) const {
    Json::Value jsonObject = ToJson();
    return JsonUtility::ToFile(path, jsonObject);
}
bool DelaunayDataGenerationScene::FromFile(const char *path) {
    Json::Value jsonObject = JsonUtility::FromFile(path);
    if (jsonObject.isNull())
        return false;
    FromJson(jsonObject);
    return true;
}

#pragma endregion

#pragma region EDITOR
#if DEBUG_MODE

void DelaunayDataGenerationScene::Edit() {
    IMGUI_UTILITY_EDIT_JSON("Json")

    ImGui::Text("Radius=%f", pointSphereSimulation.radius);
    ImGui::Text("Iterations=%d", pointSphereSimulation.GetCurrentIterations());
    if (ImGui::Button("Start generation (All)")) {
        StartToSimulateAll();
    }
    if (ImGui::Button("Start generation (Current)")) {
        StartToSimulateCurrent();
    }

    if (ImGui::Button("Generate Planet View")) {
        if (astroInstance) {
            astroInstance.reset();
        }
        astroDataTree.data.radius = pointSphereSimulation.radius;
        astroInstance = std::make_unique<AstroInstance>(astroDataTree.data);
        astroInstance->Generate();
    }
    if (ImGui::Button("Generate AstroData")) {
        astroDataTree = AstroDataTree::Generate(100, 0);
    }
    if (ImGui::Button("Generate Cube Sphere")) {
        GenerateCubeSphere();
    }
}

#endif
#pragma endregion

} // namespace Game