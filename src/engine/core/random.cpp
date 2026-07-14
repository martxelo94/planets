#include "random.hpp"

#include <cstdlib>
#include <cstring>
#include <limits.h>

#define INV_INT_MAX static_cast<float>(1.0f / INT_MAX)

namespace Engine {

float GetRandomValue01() { return GetRandomValue(0, INT_MAX) * INV_INT_MAX; }
float GetRandomValue(float min, float max) {
    return GetRandomValue01() * (max - min) + min;
}
int GetRandomValue(int min, int max) {
    return (std::rand() % (max - min + 1)) + min;
}
int GetRandomValue(unsigned int min, unsigned int max) {
    return (std::rand() % (max - min + 1)) + min;
}
vec2 GetRandomValue(const vec2 &min, const vec2 &max) {
    return {GetRandomValue(min.x, max.x),
            GetRandomValue(min.y, max.y)};
}
std::string GetRandomString(size_t length) {
    const char characters[] =
        "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    const int charactersLength = strlen(characters);
    std::string result = std::string(length, '\0');
    for (int i = 0; i < length; ++i) {
        result[i] = characters[GetRandomValue(0, charactersLength)];
    }
    return result;
}
void SetRandomSeed(unsigned seed) { std::srand(seed); }
} // namespace Engine