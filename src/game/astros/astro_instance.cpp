#include "astro_instance.hpp"
#include "core/json_utility.hpp"
#include "game/generator/generator.hpp"
#include "engine/core/debug.hpp"
#include "engine/graphics/mesh_3d.hpp"
#include "engine/graphics/texture.hpp"
#include "engine/graphics/utility.hpp"
#include "engine/math/types.hpp"
#include "engine/core/time.hpp"

#include <cmath>
#include <glad/gl.h>
#include <numeric>
#include <string_view>

#define TEXTURE_SCALE_MUL     1
#define TEXTURE_WIDTH         64 * TEXTURE_SCALE_MUL
#define TEXTURE_HEIGHT        64 * TEXTURE_SCALE_MUL
#define TEXTURE_SIZE          TEXTURE_HEIGHT *TEXTURE_WIDTH
#define TEXTURE_GRADIENT_SIZE 64

using namespace Engine;

namespace Game {
#pragma region UTILITY
// namespace {
// static void GenerateGradientTextureBuffer(TextureBuffer &tb, const ColorGradient &cg) {
//     std::array<Color32, TEXTURE_GRADIENT_SIZE> colors;
//     const ivec2 gradientTextureSize{TEXTURE_GRADIENT_SIZE, 1};
//     Texture::ColorGradientArray(colors.data(), colors.size(), cg);
//     tb.Init(gradientTextureSize, colors.data(), 4, false);
// }
// } // namespace

#pragma endregion

AstroInstance::AstroInstance(const AstroData &data)
    : data(data) {}
AstroInstance::~AstroInstance() {
#if DEBUG_MODE
    Engine::debug.info("[%s] type=%s; name=%s", __FUNCTION__, EnumName(data.type), data.name.c_str());
#endif

    // if (diffuseTexture.IsValid())
    //     diffuseTexture.Free();
    if (specularTexture.IsValid())
        specularTexture.Free();
    if (normalsTexture.IsValid())
        normalsTexture.Free();
    if (heightTexture.IsValid())
        heightTexture.Free();

    if (0 != _tileBuffers.vao) {
        glDeleteVertexArrays(1, &_tileBuffers.vao);
        glDeleteBuffers(sizeof(_tileBuffers.vbo) / sizeof(GLuint), _tileBuffers.vbo);
        int tileCount = generator.GetClosestAvailableTileNumberFromRadius(data.radius);
        generator.UnusePlanetData(tileCount);
    }
}
void AstroInstance::UpdateRotation(){
    rotation += data.rotationSpeed * Engine::time.deltaTime;
    int completeRotations = (int)(std::abs(rotation) / (M_PI * 2));
    rotation = rotation - (completeRotations * M_PI * 2 * glm::sign(rotation));
}
const Engine::mat4 &AstroInstance::GetModelTransform() const {
    return modelTransform;
}
void AstroInstance::ComputeModelTransform() {
    modelTransform = glm::translate(position) * glm::rotate(rotation, upAxis);

    // si no tiene mesh propio asumo que la mesh es unit sphere (radius=1)
    // if (!meshBuffer.IsValid())
    if (0 == _tileBuffers.vao)
        modelTransform = modelTransform * glm::scale(vec3(data.radius));
}
void AstroInstance::BindTileMesh() const {
    glBindVertexArray(_tileBuffers.vao);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _tileBuffers.ibo);
}
void AstroInstance::DrawTileMesh() const {
    glDrawElements(GL_TRIANGLES, _tileBuffers.indexCount, MESH_IDX_TYPE, 0);
}

#pragma region GENERATION

void AstroInstance::Generate() {
    debug.info("Generating Astro TYPE:%s", EnumName(data.type));

    switch (data.type) {
    case AstroType::ROCKY_PLANET: {
        // set tile mesh
        GenerateTiles();
        // GenerateGradientTextureBuffer(heightTexture, generator.GetAstroConfig(data.type).heightColors);

    } break;
    case AstroType::STAR: {
        // set light
        light.color = Color32::white;
        light.intensity = data.mass;
        light.attenuation = vec3(1.0f, 0.007f, 0.0002f);
    }
    case AstroType::GAS_GIANT:
        GenerateTexture();
        break;
    default:
        break;
    }
}
// void AstroInstance::Draw() const {
// }
void AstroInstance::GenerateTexture() {
    const AstroConfig &config = generator.GetAstroConfig(data.type);
    const Noise::Config randNoiseConf = config.surfaceNoiseConfigRanges.GetRandomValue();
    // create material textures
    std::array<std::array<float, TEXTURE_SIZE>, TEXTURE_CUBEMAP_FACE_COUNT> heightCubemap;
    {
        // reutilizamos Mesh3D::CubeMap porque asi el mapeado es identico
        // aunque no es optimo porque se usa memoria dinamica
        Mesh3D cubeMap{Mesh3D::CubeMap({}, data.radius, ivec2{TEXTURE_WIDTH - 1})};
        const TriangleIndexType faceSize = cubeMap.positions.size() / TEXTURE_CUBEMAP_FACE_COUNT;
        float maxNoiseValue = FLT_MIN, minNoiseValue = FLT_MAX;
        for (int i = 0; i < cubeMap.positions.size(); ++i) {
            vec3 p = cubeMap.positions[i];
            p = glm::normalize(p);
            p *= data.radius;

            const vec3 offset = (p + position);
            float noiseValue = Noise::Noise3D(Noise::Perlin3D, offset, randNoiseConf);
            maxNoiseValue = std::max(noiseValue, maxNoiseValue);
            minNoiseValue = std::min(noiseValue, minNoiseValue);
            // noiseValue = (noiseValue + 1) * 0.5f;
            // noiseValue = std::clamp(noiseValue, 0.0f, 1.0f);
            const int idx = i % faceSize;
            const int cubeIdx = i / faceSize;
            heightCubemap[cubeIdx][idx] = noiseValue;
        }
        debug.info("Noise value max: %f, min: %f", maxNoiseValue, minNoiseValue);
        const float noiseValueRange = maxNoiseValue - minNoiseValue;
        for (int i = 0; i < cubeMap.positions.size(); ++i) {
            const int idx = i % faceSize;
            const int cubeIdx = i / faceSize;
            float v = heightCubemap[cubeIdx][idx];
            v = (v - minNoiseValue) / noiseValueRange;
            heightCubemap[cubeIdx][idx] = v;
        }
    }
    // std::array<Color32, TEXTURE_GRADIENT_SIZE> diffuse;
    std::array<std::array<u8vec3, TEXTURE_SIZE>, TEXTURE_CUBEMAP_FACE_COUNT> normals;
    // std::array<uint8_t, TEXTURE_GRADIENT_SIZE> specular{0};
    const ivec2 textureSize{TEXTURE_WIDTH, TEXTURE_HEIGHT};
    // const ivec2 gradientTextureSize{TEXTURE_GRADIENT_SIZE, 1};
    // Texture::ColorGradientArray(diffuse.data(), diffuse.size(), config.heightColors);
    for (int i = 0; i < TEXTURE_CUBEMAP_FACE_COUNT; ++i)
        Texture::HeightMapToNormalMap(heightCubemap[i].data(), normals[i].data(), textureSize);
    const void *skyboxTextureRawData[TEXTURE_CUBEMAP_FACE_COUNT];
    for (int i = 0; i < TEXTURE_CUBEMAP_FACE_COUNT; ++i)
        skyboxTextureRawData[i] = normals[i].data();

    // GenerateGradientTextureBuffer(diffuseTexture, config.heightColors);
    // material.diffuseTexture.Init(gradientTextureSize, diffuse.data(), 4, false);
    normalsTexture.InitCubemap(textureSize, skyboxTextureRawData, 3, true);
    // material.specularTexture.Init(gradientTextureSize, specular.data(), 1, false);
    specularTexture.Init(Texture::CreateColorPixel(Color32::white));

    diffuseColor = Color32::white;
    specularColor = Color32::white;

    std::array<std::array<uint8_t, TEXTURE_SIZE>, TEXTURE_CUBEMAP_FACE_COUNT> heightMapBytes;
    for (int j = 0; j < TEXTURE_CUBEMAP_FACE_COUNT; ++j)
        for (int i = 0; i < TEXTURE_SIZE; ++i)
            heightMapBytes[j][i] = (uint8_t)(heightCubemap[j][i] * 255);
    for (int i = 0; i < TEXTURE_CUBEMAP_FACE_COUNT; ++i)
        skyboxTextureRawData[i] = heightMapBytes[i].data();
    heightTexture.InitCubemap(textureSize, skyboxTextureRawData, 1, true);
}

void AstroInstance::GenerateTiles() {
    const AstroConfig &config = generator.GetAstroConfig(data.type);
    const Noise::Config randNoiseConf = config.surfaceNoiseConfigRanges.GetRandomValue();
    int tileCount = generator.GetClosestAvailableTileNumberFromRadius(data.radius);
    debug.info("[AstroInstance::GenerateTiles] radius=%f, tileCount=%d", data.radius, tileCount);
    const Generator::PlanetData &pd = generator.UsePlanetData(tileCount);
    planetData = &pd;
    assert(pd.GetPoints().size() == tileCount);
    _maxLayerCount = config.heightLayerRange.GetRandomValue();
    std::vector<float> tileHeights(tileCount, 0.0f);
    std::vector<uint8_t> tileLayerCount(tileCount, 0);
    tiles.resize(tileCount);
    for (int i = 0; i < tileHeights.size(); ++i) {
        const vec3 point = pd.GetPoints()[i];
        const vec3 offset = (point + position);
        float noiseValue = Noise::Noise3D(Noise::Perlin3D, offset, randNoiseConf);
        noiseValue = (noiseValue + 1) * 0.5f;
        noiseValue = std::clamp(noiseValue, 0.0f, 1.0f);
        tileHeights[i] = noiseValue;
        // tileLayerCount[i] = glm::mix((uint8_t)0, _maxLayerCount, noiseValue);
        tileLayerCount[i] = noiseValue * _maxLayerCount;
    }

    assert(0 == _tileBuffers.vao);
    glGenVertexArrays(1, &_tileBuffers.vao);
    glBindVertexArray(_tileBuffers.vao);

    // points
    glBindBuffer(GL_ARRAY_BUFFER, pd.GetPointsVBO());
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
    // tile data
    const int attribStartIdx = 1;
    MeshBuffer::CreateAttributeBuffer(_tileBuffers.vbo + TileDataVBO::NORMAL, pd.GetPoints().data(),
                                      attribStartIdx + TileDataVBO::NORMAL, sizeof(vec3), 3, tileCount,
                                      GL_FLOAT, GL_TRUE);
    // MeshBuffer::CreateAttributeBuffer(_tileBuffers.vbo + TileDataVBO::LAYER_HEIGHT, tileLayerCount.data(),
    //                                   attribStartIdx + TileDataVBO::LAYER_HEIGHT, sizeof(uint8_t), 1, tileCount,
    //                                   GL_UNSIGNED_BYTE, GL_FALSE);
    glGenBuffers(1, _tileBuffers.vbo + TileDataVBO::NORMAL);
    glBindBuffer(GL_ARRAY_BUFFER, *(_tileBuffers.vbo + TileDataVBO::NORMAL));
    glBufferData(GL_ARRAY_BUFFER, sizeof(uint8_t) * tileCount, tileLayerCount.data(),
                 GL_STATIC_DRAW);
    glEnableVertexAttribArray(attribStartIdx + TileDataVBO::LAYER_HEIGHT);
    glVertexAttribIPointer(attribStartIdx + TileDataVBO::LAYER_HEIGHT, 1, GL_UNSIGNED_BYTE, 0, 0);

    // el VAO recuerda IBO al hacer bind
    _tileBuffers.ibo = pd.GetIBO();
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _tileBuffers.ibo);
    _tileBuffers.indexCount = pd.GetDelaunayData().triangles.size();

    glBindVertexArray(0);
}
void AstroInstance::GenerateTileMeshBuffer() {
}
void AstroInstance::CreateTileMesh(TriangleIndexType tileIdx, std::vector<vec3> &points, std::vector<TriangleIndexType> &indices) {
}
// void AstroInstance::SetShaderProgram() {
// }
// void AstroInstance::SetMeshBuffer() {
// }
#pragma endregion

#pragma region DRAW

void AstroInstance::DrawRockyPlanet(const AstroMaterials::TiledPlanet &material) const {
    const mat4 m = GetModelTransform();
    SetUniform(material.mLoc, m);
    SetUniform(material.layerHeightCountLoc, _maxLayerCount);
    generator.GetAstroConfigColorGradientTextureBuffer(data.type).Bind(0);
    BindTileMesh();
    DrawTileMesh();
}
void AstroInstance::SetUntiledShadedAstroUniforms(const AstroMaterials::UntiledShadedAstro &material) const {
    const mat4 m = GetModelTransform();
    SetUniform(material.mLoc, m);

    diffuseColor.SetUniformRGB(material.diffuseColorLoc);
    specularColor.SetUniformRGB(material.specularColorLoc);

    generator.GetAstroConfigColorGradientTextureBuffer(data.type).Bind(0);
    normalsTexture.Bind(1);
    specularTexture.Bind(2);
    heightTexture.Bind(3);
}
void AstroInstance::SetGlowingAstroUniforms(const AstroMaterials::GlowingAstro &material, const Engine::mat4 &vp) const {

    const mat4 mvp = vp * GetModelTransform();
    SetUniform(material.transformLoc, mvp);
    light.color.SetUniformRGB(material.colorLoc);
    SetUniform(material.intensityLoc, light.intensity);
    SetUniform(material.colorPowerLoc, (float)generator.GetAstroConfig(data.type).colorPower);
    generator.GetAstroConfigColorGradientTextureBuffer(data.type).Bind(0);
    heightTexture.Bind(1);
}
#pragma endregion

#pragma region JSON
Json::Value AstroInstance::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(position)] = JsonUtility::ToJson(position);
    jsonObject[VAR_NAME(rotation)] = JsonUtility::ToJson(rotation);
    jsonObject[VAR_NAME(light)] = JsonUtility::ToJson(light);
    return jsonObject;
}
void AstroInstance::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(position)], position);
    JsonUtility::FromJson(jsonObject[VAR_NAME(rotation)], rotation);
    JsonUtility::FromJson(jsonObject[VAR_NAME(light)], light);
}
#pragma endregion

#pragma region EDITOR
#if DEBUG_MODE
void AstroInstance::Edit() {
    const std::string nodeStr = "Json - " + data.name;
    IMGUI_UTILITY_EDIT_JSON(nodeStr.c_str())
    // if (diffuseTextureData.IsValid())
    //     Editor::Gui::Image(diffuseTextureData);
    // if (normalsTexture.IsValid()) {
    //     ImGui::Text("Normals Texture");
    //     normalsTexture.EditorView({128, 128});
    // }
    // if (specularTexture.IsValid()) {
    //     ImGui::Text("Specular Texture");
    //     specularTexture.EditorView({128, 128});
    // }
}
#endif
#pragma endregion

} // namespace Game