#ifndef RANDOM_C
#define RANDOM_C

#include <string>

namespace Engine {
float GetRandomValue01();
float GetRandomValue(float min, float max);
int GetRandomValue(int min, int max);
std::string GetRandomString(size_t length);
void SetRandomSeed(unsigned seed);
} // namespace Engine
#endif