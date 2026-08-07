#include "geometry.hpp"
#include <assert.h>

namespace Engine::Math {

vec2 ComputeAveragePoint(const vec2 *points, const int size) {
    vec2 result = {0.0f, 0.0f};
    for (int i = 0; i < size; ++i)
        result += points[i];
    result /= (float)size;
    return result;
}
float ComputeVolume(const float mass, const float density) {
    return mass / density;
}
float ComputeDensity(const float mass, const float volume) {
    return mass / volume;
}
float ComputeMass(const float density, const float volume) {
    return density * volume;
}
float ComputeSphereVolume(const float radius) {
    return (4.0f / 3.0f) * M_PI * pow(radius, 3);
}
float ComputeSphereRadiusFromVolume(const float volume) {
    return pow(volume / ((4.0f / 3.0f) * M_PI), 1.0f / 3.0f);
}
float ComputeSphereRadiusFromArea(const float area) {
    return sqrt(area / (4.0f * M_PI));
}
float ComputeSphereArea(const float radius) { return 4 * M_PI * radius * radius; }
float ComputeSphereRadiusFromMassAndDensity(const float mass,
                                            const float density) {
    return ComputeSphereRadiusFromVolume(ComputeVolume(mass, density));
}
float ComputeMassFromSphereRadiusAndDensity(const float radius,
                                            const float density) {
    return ComputeMass(density, ComputeSphereVolume(radius));
}
float ComputeDensityFromSphereRadiusAndMass(const float radius,
                                            const float mass) {
    return ComputeDensity(mass, ComputeSphereVolume(radius));
}
std::vector<float> GaussianDistribution(size_t count, float deviation) {
    assert(deviation > 0.0f);
    std::vector<float> distribution;
    distribution.reserve(count);
    const float deviation2 = deviation * deviation;
    const float c = 1.0f / sqrtf(2.0f * glm::pi<float>() * deviation2);
    const float divisor = 2.0f * deviation2;
    const float invDivisor = 1.0f / divisor;
    for (int x = 0; x < count; ++x) {
        float fx = c * expf(-x * x * invDivisor);
        distribution.push_back(fx);
    }
    return distribution;
}
} // namespace Engine::Math
