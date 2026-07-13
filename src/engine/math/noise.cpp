#include "noise.hpp"
#include "engine/defines.hpp"
#include <noise/module/perlin.h>

namespace Engine {
#pragma region NOISE CONFIG
Json::Value Noise::Config::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(frequency)] = JsonUtility::ToJson(frequency);
    jsonObject[VAR_NAME(lacunarity)] = JsonUtility::ToJson(lacunarity);
    jsonObject[VAR_NAME(persistence)] = JsonUtility::ToJson(persistence);
    jsonObject[VAR_NAME(octals)] = JsonUtility::ToJson(octals);
    return jsonObject;
}
void Noise::Config::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(frequency)], frequency);
    JsonUtility::FromJson(jsonObject[VAR_NAME(lacunarity)], lacunarity);
    JsonUtility::FromJson(jsonObject[VAR_NAME(persistence)], persistence);
    JsonUtility::FromJson(jsonObject[VAR_NAME(octals)], octals);
}

#pragma endregion

#pragma region NOISE CONFIG RANGES

Noise::Config Noise::ConfigRanges::GetRandomValue() const {
    return {
        frequency.GetRandomValue(),
        lacunarity.GetRandomValue(),
        persistence.GetRandomValue(),
        octals.GetRandomValue()};
}
Json::Value Noise::ConfigRanges::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(frequency)] = JsonUtility::ToJson(frequency);
    jsonObject[VAR_NAME(lacunarity)] = JsonUtility::ToJson(lacunarity);
    jsonObject[VAR_NAME(persistence)] = JsonUtility::ToJson(persistence);
    jsonObject[VAR_NAME(octals)] = JsonUtility::ToJson(octals);
    return jsonObject;
}
void Noise::ConfigRanges::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(frequency)], frequency);
    JsonUtility::FromJson(jsonObject[VAR_NAME(lacunarity)], lacunarity);
    JsonUtility::FromJson(jsonObject[VAR_NAME(persistence)], persistence);
    JsonUtility::FromJson(jsonObject[VAR_NAME(octals)], octals);
}

#pragma endregion

#pragma region NOISE ALGORITHMS
namespace {
#define HASH_MASK 255
// this hash is for PerlinNoise
int hash[(HASH_MASK + 1) * 2] = {
    151, 160, 137, 91, 90, 15, 131, 13, 201, 95, 96, 53, 194, 233, 7, 225, 140,
    36, 103, 30, 69, 142, 8, 99, 37, 240, 21, 10, 23, 190, 6, 148, 247, 120,
    234, 75, 0, 26, 197, 62, 94, 252, 219, 203, 117, 35, 11, 32, 57, 177, 33,
    88, 237, 149, 56, 87, 174, 20, 125, 136, 171, 168, 68, 175, 74, 165, 71,
    134, 139, 48, 27, 166, 77, 146, 158, 231, 83, 111, 229, 122, 60, 211, 133,
    230, 220, 105, 92, 41, 55, 46, 245, 40, 244, 102, 143, 54, 65, 25, 63, 161,
    1, 216, 80, 73, 209, 76, 132, 187, 208, 89, 18, 169, 200, 196, 135, 130,
    116, 188, 159, 86, 164, 100, 109, 198, 173, 186, 3, 64, 52, 217, 226, 250,
    124, 123, 5, 202, 38, 147, 118, 126, 255, 82, 85, 212, 207, 206, 59, 227,
    47, 16, 58, 17, 182, 189, 28, 42, 223, 183, 170, 213, 119, 248, 152, 2, 44,
    154, 163, 70, 221, 153, 101, 155, 167, 43, 172, 9, 129, 22, 39, 253, 19, 98,
    108, 110, 79, 113, 224, 232, 178, 185, 112, 104, 218, 246, 97, 228, 251, 34,
    242, 193, 238, 210, 144, 12, 191, 179, 162, 241, 81, 51, 145, 235, 249, 14,
    239, 107, 49, 192, 214, 31, 181, 199, 106, 157, 184, 84, 204, 176, 115, 121,
    50, 45, 127, 4, 150, 254, 138, 236, 205, 93, 222, 114, 67, 29, 24, 72, 243,
    141, 128, 195, 78, 66, 215, 61, 156, 180,
    // repeated for the second hash
    151, 160, 137, 91, 90, 15, 131, 13, 201, 95, 96, 53, 194, 233, 7, 225, 140,
    36, 103, 30, 69, 142, 8, 99, 37, 240, 21, 10, 23, 190, 6, 148, 247, 120,
    234, 75, 0, 26, 197, 62, 94, 252, 219, 203, 117, 35, 11, 32, 57, 177, 33,
    88, 237, 149, 56, 87, 174, 20, 125, 136, 171, 168, 68, 175, 74, 165, 71,
    134, 139, 48, 27, 166, 77, 146, 158, 231, 83, 111, 229, 122, 60, 211, 133,
    230, 220, 105, 92, 41, 55, 46, 245, 40, 244, 102, 143, 54, 65, 25, 63, 161,
    1, 216, 80, 73, 209, 76, 132, 187, 208, 89, 18, 169, 200, 196, 135, 130,
    116, 188, 159, 86, 164, 100, 109, 198, 173, 186, 3, 64, 52, 217, 226, 250,
    124, 123, 5, 202, 38, 147, 118, 126, 255, 82, 85, 212, 207, 206, 59, 227,
    47, 16, 58, 17, 182, 189, 28, 42, 223, 183, 170, 213, 119, 248, 152, 2, 44,
    154, 163, 70, 221, 153, 101, 155, 167, 43, 172, 9, 129, 22, 39, 253, 19, 98,
    108, 110, 79, 113, 224, 232, 178, 185, 112, 104, 218, 246, 97, 228, 251, 34,
    242, 193, 238, 210, 144, 12, 191, 179, 162, 241, 81, 51, 145, 235, 249, 14,
    239, 107, 49, 192, 214, 31, 181, 199, 106, 157, 184, 84, 204, 176, 115, 121,
    50, 45, 127, 4, 150, 254, 138, 236, 205, 93, 222, 114, 67, 29, 24, 72, 243,
    141, 128, 195, 78, 66, 215, 61, 156, 180};
float smooth(float t) { return t * t * t * (t * (t * 6.f - 15.f) + 10.f); }
} // namespace

float Noise::Perlin2D(const vec2 &point, float freq) {
    const vec2 p(point * freq);
    int ix0 = (int)glm::floor(p.x);
    int iy0 = (int)glm::floor(p.y);
    float tx0 = p.x - ix0;
    float ty0 = p.y - iy0;
    const float tx1 = tx0 - 1.f;
    const float ty1 = ty0 - 1.f;
    ix0 &= HASH_MASK;
    iy0 &= HASH_MASK;
    const int ix1 = ix0 + 1;
    const int iy1 = iy0 + 1;

    const int h0 = hash[ix0], h1 = hash[ix1];
    // define gradients
    const vec2 gradients[8] = {vec2{1, 0},
                               vec2{-1, 0},
                               vec2{0, 1},
                               vec2{0, -1},
                               glm::normalize(vec2{1, 1}),
                               glm::normalize(vec2{-1, 1}),
                               glm::normalize(vec2{1, -1}),
                               glm::normalize(vec2{-1, -1})};
    const int gradientMask = sizeof(gradients) / sizeof(vec2) - 1;
    const vec2 g00 = gradients[hash[h0 + iy0] & gradientMask];
    const vec2 g10 = gradients[hash[h1 + iy0] & gradientMask];
    const vec2 g01 = gradients[hash[h0 + iy1] & gradientMask];
    const vec2 g11 = gradients[hash[h1 + iy1] & gradientMask];

    const float v00 = glm::dot(g00, vec2{tx0, ty0});
    const float v10 = glm::dot(g10, vec2{tx1, ty0});
    const float v01 = glm::dot(g01, vec2{tx0, ty1});
    const float v11 = glm::dot(g11, vec2{tx1, ty1});

    tx0 = smooth(tx0);
    ty0 = smooth(ty0);

    return glm::mix(glm::mix(v00, v10, tx0), glm::mix(v01, v11, tx0), ty0) *
           (float)sqrt(2);
}

float Noise::Perlin3D(const vec3 &point, float freq) {
    const vec3 p(point * freq);
    int ix0 = (int)glm::floor(p.x);
    int iy0 = (int)glm::floor(p.y);
    int iz0 = (int)glm::floor(p.z);
    const float tx0 = p.x - ix0;
    const float ty0 = p.y - iy0;
    const float tz0 = p.z - iz0;
    const float tx1 = tx0 - 1.f;
    const float ty1 = ty0 - 1.f;
    const float tz1 = tz0 - 1.f;
    ix0 &= HASH_MASK;
    iy0 &= HASH_MASK;
    iz0 &= HASH_MASK;
    const int ix1 = ix0 + 1;
    const int iy1 = iy0 + 1;
    const int iz1 = iz0 + 1;

    const int h0 = hash[ix0];
    const int h1 = hash[ix1];
    const int h00 = hash[h0 + iy0];
    const int h01 = hash[h0 + iy1];
    const int h10 = hash[h1 + iy0];
    const int h11 = hash[h1 + iy1];
    const vec3 gradients[] = {glm::normalize(vec3{1.f, 1.f, 0.f}),
                              glm::normalize(vec3{-1.f, 1.f, 0.f}),
                              glm::normalize(vec3{1.f, -1.f, 0.f}),
                              glm::normalize(vec3{-1.f, -1.f, 0.f}),
                              glm::normalize(vec3{1.f, 0.f, 1.f}),
                              glm::normalize(vec3{-1.f, 0.f, 1.f}),
                              glm::normalize(vec3{1.f, 0.f, -1.f}),
                              glm::normalize(vec3{-1.f, 0.f, -1.f}),
                              glm::normalize(vec3{0.f, 1.f, 1.f}),
                              glm::normalize(vec3{0.f, -1.f, 1.f}),
                              glm::normalize(vec3{0.f, 1.f, -1.f}),
                              glm::normalize(vec3{0.f, -1.f, -1.f}),
                              glm::normalize(vec3{1.f, 1.f, 0.f}),
                              glm::normalize(vec3{-1.f, 1.f, 0.f}),
                              glm::normalize(vec3{0.f, -1.f, 1.f}),
                              glm::normalize(vec3{0.f, -1.f, -1.f})};
    const int gradientMask = sizeof(gradients) / sizeof(vec3) - 1;
    const vec3 g000 = gradients[hash[h00 + iz0] & gradientMask];
    const vec3 g001 = gradients[hash[h00 + iz1] & gradientMask];
    const vec3 g010 = gradients[hash[h01 + iz0] & gradientMask];
    const vec3 g011 = gradients[hash[h01 + iz1] & gradientMask];
    const vec3 g100 = gradients[hash[h10 + iz0] & gradientMask];
    const vec3 g101 = gradients[hash[h10 + iz1] & gradientMask];
    const vec3 g110 = gradients[hash[h11 + iz0] & gradientMask];
    const vec3 g111 = gradients[hash[h11 + iz1] & gradientMask];

    const float v000 = glm::dot(g000, vec3{tx0, ty0, tz0});
    const float v001 = glm::dot(g001, vec3{tx0, ty0, tz1});
    const float v010 = glm::dot(g010, vec3{tx0, ty1, tz0});
    const float v011 = glm::dot(g011, vec3{tx0, ty1, tz1});
    const float v100 = glm::dot(g100, vec3{tx1, ty0, tz0});
    const float v101 = glm::dot(g101, vec3{tx1, ty0, tz1});
    const float v110 = glm::dot(g110, vec3{tx1, ty1, tz0});
    const float v111 = glm::dot(g111, vec3{tx1, ty1, tz1});

    float tx = smooth(tx0);
    float ty = smooth(ty0);
    float tz = smooth(tz0);

    return glm::mix(
        glm::mix(glm::mix(v000, v100, tx), glm::mix(v010, v110, tx), ty),
        glm::mix(glm::mix(v001, v101, tx), glm::mix(v011, v111, tx), ty), tz);
}

float Noise::Value2D(const vec2 &point, float freq) {
    const vec2 p(point * freq);
    int ix0 = (int)glm::floor(p.x);
    int iy0 = (int)glm::floor(p.y);
    float tx = p.x - ix0;
    float ty = p.y - iy0;
    ix0 &= HASH_MASK;
    iy0 &= HASH_MASK;
    const int ix1 = ix0 + 1;
    const int iy1 = iy0 + 1;

    const int h0 = hash[ix0], h1 = hash[ix1];
    const int h00 = hash[h0 + iy0];
    const int h10 = hash[h1 + iy0];
    const int h01 = hash[h0 + iy1];
    const int h11 = hash[h1 + iy1];

    tx = smooth(tx);
    ty = smooth(ty);

    return glm::mix(glm::mix(h00, h10, tx), glm::mix(h01, h11, tx), ty) *
           (1.f / HASH_MASK);
}

float Noise::Noise2D(Function2D noiseFn, const vec2 &point, float freq,
                     float lacunarity, float persistence, uint8_t oct) {
    float sum = noiseFn(point, freq);
    float amplitude = 1.f;
    float range = 1.f;
    for (int o = 0; o < oct; o++) {
        freq *= lacunarity;
        amplitude *= persistence;
        range += amplitude;
        sum += noiseFn(point, freq) * amplitude;
    }
    sum = sum / range;
    return sum;
}

float Noise::Noise3D(Function3D noiseFn, const vec3 &point, float freq,
                     float lacunarity, float persistence, uint8_t oct) {
    // noise::module::Perlin perlin;
    // perlin.SetFrequency(freq);
    // perlin.SetLacunarity(lacunarity);
    // perlin.SetPersistence(persistence);
    // perlin.SetOctaveCount(oct);
    // return perlin.GetValue(point.x, point.y, point.z);
    float sum = noiseFn(point, freq);
    float amplitude = 1.f;
    float range = 1.f;
    for (int o = 0; o < oct; o++) {
        freq *= lacunarity;
        amplitude *= persistence;
        range += amplitude;
        sum += noiseFn(point, freq) * amplitude;
    }
    sum = sum / range;
    return sum;
}

std::vector<float> Noise::CreateDepthTexture(Function2D noiseFn,
                                             const ivec2 &size,
                                             const vec2 &offset, float freq,
                                             float lacunarity,
                                             float persistence, uint8_t oct) {
    // create texture pixels
    std::vector<float> tex(size.x * size.y);

    const vec2 p00 = vec2{-0.5f, -0.5f};
    const vec2 p10 = vec2{0.5f, -0.5f};
    const vec2 p01 = vec2{-0.5f, 0.5f};
    const vec2 p11 = vec2{0.5f, 0.5f};

    const float xStep = 1.f / size.x;
    const float yStep = 1.f / size.y;
    for (uint32_t y = 0; y < size.y; ++y) {
        float t = (y + 0.5f) * yStep + offset.y;
        const vec2 p0 = glm::mix(p00, p01, t);
        const vec2 p1 = glm::mix(p10, p11, t);
        const uint32_t rowIdx = y * size.x;
        for (uint32_t x = 0; x < size.x; ++x) {
            t = (x + 0.5f) * xStep + offset.x;
            const vec2 p = glm::mix(p0, p1, t);
            float sample = Noise2D(noiseFn, p, freq, lacunarity, persistence, oct);
            // clamp
            sample = (sample + 1) / 2;
            sample = glm::clamp(sample, 0.f, 1.f);
            assert(sample >= 0 && sample <= 1);
            // set pixel
            const uint32_t idx = rowIdx + x;
            tex[idx] = sample;
        }
    }
    return tex;
}
#pragma endregion
} // namespace Engine