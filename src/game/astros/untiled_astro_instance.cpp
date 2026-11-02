#include "untiled_astro_instance.hpp"
#include "engine/graphics/texture_buffer.hpp"
#include "game/astros/astro_instance.hpp"
#include "game/astros/astro_type.hpp"
#include "game/generator/astro_config.hpp"
#include "game/generator/generator.hpp"

#include "engine/graphics/color.hpp"
#include "engine/graphics/primitive.hpp"
#include "engine/math/noise.hpp"
#include "engine/core/debug.hpp"
#include "engine/graphics/texture.hpp"
#include "engine/graphics/mesh_3d.hpp"
#include "graphics/types.hpp"

#include <glm/geometric.hpp>
#include <noise/module/perlin.h>

using namespace Engine;

#define TEXTURE_SCALE_MUL     1
#define TEXTURE_WIDTH         64 * TEXTURE_SCALE_MUL
#define TEXTURE_HEIGHT        64 * TEXTURE_SCALE_MUL
#define TEXTURE_SIZE          TEXTURE_HEIGHT *TEXTURE_WIDTH
#define TEXTURE_GRADIENT_SIZE 64

namespace Game {

UntiledAstroInstance::~UntiledAstroInstance() {
    material.Free();
    heightTexture.Free();
}

void UntiledAstroInstance::Generate() {
    debug.info("Generating Astro TYPE:%s", nameAstroType[data.type]);
    const AstroConfig &config = generator.GetAstroConfig(data.type);
    const Noise::Config randNoiseConf = config.surfaceNoiseConfigRanges.GetRandomValue();
    // create material textures
    std::array<std::array<float, TEXTURE_SIZE>, TEXTURE_CUBEMAP_FACE_COUNT> heightCubemap;
    {
        // reutilizamos Mesh3D::CubeMap porque asi el mapeado es identico
        // aunque no es optimo porque se usa memoria dinamica
        Mesh3D cubeMap{Mesh3D::CubeMap({}, data.radius, ivec2{TEXTURE_WIDTH - 1})};
        const TriangleIndexType faceSize = cubeMap.positions.size() / TEXTURE_CUBEMAP_FACE_COUNT;
        for (int i = 0; i < cubeMap.positions.size(); ++i) {
            vec3 p = cubeMap.positions[i];
            p = glm::normalize(p);
            p *= data.radius;

            const vec3 offset = (p + position);
            float noiseValue = Noise::Noise3D(Noise::Perlin3D, offset, randNoiseConf);
            noiseValue = (noiseValue + 1) * 0.5f;
            noiseValue = std::clamp(noiseValue, 0.0f, 1.0f);
            const int idx = i % faceSize;
            const int cubeIdx = i / faceSize;
            heightCubemap[cubeIdx][idx] = noiseValue;
        }
    }
    std::array<Color32, TEXTURE_GRADIENT_SIZE> diffuse;
    std::array<std::array<u8vec3, TEXTURE_SIZE>, TEXTURE_CUBEMAP_FACE_COUNT> normals;
    std::array<uint8_t, TEXTURE_GRADIENT_SIZE> specular{0};
    const ivec2 textureSize{TEXTURE_WIDTH, TEXTURE_HEIGHT};
    const ivec2 gradientTextureSize{TEXTURE_GRADIENT_SIZE, 1};
    Texture::ColorGradientArray(diffuse.data(), diffuse.size(), config.heightColors);
    for (int i = 0; i < TEXTURE_CUBEMAP_FACE_COUNT; ++i)
        Texture::HeightMapToNormalMap(heightCubemap[i].data(), normals[i].data(), textureSize);
    const void *skyboxTextureRawData[TEXTURE_CUBEMAP_FACE_COUNT];
    for (int i = 0; i < TEXTURE_CUBEMAP_FACE_COUNT; ++i)
        skyboxTextureRawData[i] = normals[i].data();

    material.diffuseTexture.Init(gradientTextureSize, diffuse.data(), 4, false);
    material.normalsTexture.InitCubemap(textureSize, skyboxTextureRawData, 3, true);
    material.specularTexture.Init(gradientTextureSize, specular.data(), 1, false);

    material.diffuseColor = Color32::white;
    material.specularColor = Color32::white;

    std::array<std::array<uint8_t, TEXTURE_SIZE>, TEXTURE_CUBEMAP_FACE_COUNT> heightMapBytes;
    for (int j = 0; j < TEXTURE_CUBEMAP_FACE_COUNT; ++j)
        for (int i = 0; i < TEXTURE_SIZE; ++i)
            heightMapBytes[j][i] = (uint8_t)(heightCubemap[j][i] * 255);
    for (int i = 0; i < TEXTURE_CUBEMAP_FACE_COUNT; ++i)
        skyboxTextureRawData[i] = heightMapBytes[i].data();
    heightTexture.InitCubemap(textureSize, skyboxTextureRawData, 1, true);
}

// void UntiledAstroInstance::Draw() const {
//     float scale = data.radius;
//     mat4 transform =
//         AstroInstance::GetModelTransform() * glm::scale(vec3_ones * scale);
//     // DrawMesh(mesh, material, transform);
//     Color32 c = data.type == AstroType::STAR        ? Color32::white
//                 : data.type == AstroType::GAS_GIANT ? Color32::red
//                                                     : Color32::green;
//     primitive.DrawSphere(position, scale, c);
//     // if (data.type == AstroType::STAR)
//     //   DrawSphereWires(position, scale, 12, 20, BLACK);
// }
void UntiledAstroInstance::ComputeModelTransform() {
    AstroInstance::ComputeModelTransform();
    modelTransform = modelTransform * glm::scale(vec3(1.0f) * data.radius);
}
} // namespace Game
