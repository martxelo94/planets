#ifndef GEOMETRY_HPP
#define GEOMETRY_HPP

#include "types.hpp"

namespace Engine::Math {

vec2 ComputeAveragePoint(const vec2 *points, const int size);
float ComputeVolume(const float mass, const float density);
float ComputeDensity(const float mass, const float volume);
float ComputeMass(const float density, const float volume);
float ComputeSphereVolume(const float radius);
float ComputeSphereRadiusFromVolume(const float volume);
float ComputeSphereRadiusFromArea(const float area);
float ComputeSphereArea(const float radius);
float ComputeSphereRadiusFromMassAndDensity(const float mass,
                                            const float density);
float ComputeMassFromSphereRadiusAndDensity(const float radius,
                                            const float density);
float ComputeDensityFromSphereRadiusAndMass(const float radius,
                                            const float mass);
std::vector<float> GaussianDistribution(size_t count, float deviation);
} // namespace Engine::Math

#endif
