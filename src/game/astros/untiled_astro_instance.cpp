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

#include <noise/module/perlin.h>

using namespace Engine;

#define TEXTURE_SCALE_MUL 2
#define TEXTURE_WIDTH     256 * TEXTURE_SCALE_MUL
#define TEXTURE_HEIGHT    128 * TEXTURE_SCALE_MUL
#define TEXTURE_SIZE      TEXTURE_HEIGHT *TEXTURE_WIDTH

namespace Game {

void UntiledAstroInstance::Generate() {
    debug.info("Generating Astro TYPE:%s", nameAstroType[data.type]);
    const AstroConfig &config = generator.GetAstroConfig(data.type);
    // create material textures
    std::array<float, TEXTURE_SIZE> heightMap;
    const vec2 textureScale = config.textureScaleRange.GetRandomValue();
    // recorrer la esfera en coordenadas polares
    const float yStep = M_PI / float(TEXTURE_HEIGHT);
    const float xStep = (M_PI * 2) / float(TEXTURE_WIDTH);
    float currentYRadians = yStep * 0.5f;
    vec3 spherePoint;
    Noise::Config randNoiseConf = config.surfaceNoiseConfigRanges.GetRandomValue();
    for (int y = 0; y < TEXTURE_HEIGHT; ++y) {
        const float hRadius = cos(currentYRadians) * data.radius;
        spherePoint.y = sin(currentYRadians) * data.radius;
        currentYRadians += yStep;
        float currentXRadians = xStep * 0.5f;
        for (int x = 0; x < TEXTURE_WIDTH; ++x) {
            spherePoint.x = hRadius * cos(currentXRadians);
            spherePoint.z = hRadius * sin(currentXRadians);
            currentXRadians += xStep;
            // const vec3 offset = (spherePoint + position) * 0.01f;
            const vec3 offset = (spherePoint + position);
            float noiseValue = Noise::Noise3D(Noise::Perlin3D, offset, randNoiseConf);
            // float noiseValue = Noise::Noise2D(Noise::Value2D, {x, y}, randNoiseConf);
            noiseValue = (noiseValue + 1) * 0.5f;
            // assert(noiseValue >= 0 && noiseValue <= 1);
            // noiseValue = glm::clamp(noiseValue, 0.0f, 1.0f);
            const int idx = y * TEXTURE_WIDTH + x;
            heightMap[idx] = noiseValue;
        }
    }
    std::array<Color32, TEXTURE_SIZE> diffuse;
    std::array<u8vec3, TEXTURE_SIZE> normals;
    std::array<uint8_t, TEXTURE_SIZE> specular;
    const ivec2 textureSize = {TEXTURE_WIDTH, TEXTURE_HEIGHT};

    Texture::HeightMapToGradientColors(heightMap.data(), diffuse.data(), textureSize, config.heightColors);
    Texture::HeightMapToNormalMap(heightMap.data(), normals.data(), textureSize);

    material.diffuseTexture.Init(textureSize, diffuse.data(), 4, true);
    // Texture texture;
    // texture.FromFile(ResourcesPath("images/earthwowater.jpg").c_str());
    // material.diffuseTexture.Init(texture);
    // material.diffuseTexture = TextureBuffer::CreateCheckerPattern({20, 20}, 4);
    // material.diffuseTexture = TextureBuffer::CreateColorTextureBuffer(Color32::yellow);
    // material.diffuseTexture = TextureBuffer::CreateColorTextureBuffer(Color32::white);
    // material.diffuseTexture.Load(ResourcesPath("images/awesomeface.png").c_str());

    material.normalsTexture.Init(textureSize, normals.data(), 3, true);
    // texture.FromFile(ResourcesPath("images/earthwowater_normal.jpg").c_str());
    // material.normalsTexture.Init(texture);

    material.specularTexture.Init(textureSize, specular.data(), 1, true);
    material.diffuseColor = Color32::white;
    material.specularColor = Color32::white;

    std::array<uint8_t, TEXTURE_SIZE> heightMapBytes;
    for (int i = 0; i < TEXTURE_SIZE; ++i)
        heightMapBytes[i] = (uint8_t)(heightMap[i] * 255);
    heightTexture.Init(textureSize, heightMapBytes.data(), 1, true);
}

void UntiledAstroInstance::Draw() const {
    float scale = data.radius;
    mat4 transform =
        AstroInstance::GetTransform() * glm::scale(vec3_ones * scale);
    // DrawMesh(mesh, material, transform);
    Color32 c = data.type == AstroType::STAR        ? Color32::white
                : data.type == AstroType::GAS_GIANT ? Color32::red
                                                    : Color32::green;
    primitive.DrawSphere(position, scale, c);
    // if (data.type == AstroType::STAR)
    //   DrawSphereWires(position, scale, 12, 20, BLACK);
}
Engine::mat4 UntiledAstroInstance::GetTransform() const {
    return AstroInstance::GetTransform() * glm::scale(vec3(1.0f) * data.radius);
}
} // namespace Game
