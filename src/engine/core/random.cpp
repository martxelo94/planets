#include "random.hpp"
#include <cstring>
#include <limits.h>
#include <raylib.h>

#define INV_INT_MAX static_cast<float>(1.0f / INT_MAX)

float GetRandomValue01() { return GetRandomValue(0, INT_MAX) * INV_INT_MAX; }
float GetRandomValue(float min, float max)
{
  return GetRandomValue01() * (max - min) + min;
}

std::string GetRandomString(size_t length) {
  const char characters[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
  const int charactersLength = strlen(characters);
  std::string result = std::string(length, '\0');
  for(int i = 0; i < length; ++i){
    result[i] = characters[GetRandomValue(0, charactersLength)];
  }
  return result;
}