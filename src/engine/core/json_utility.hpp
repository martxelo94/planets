#ifndef JSON_UTILITY_HPP
#define JSON_UTILITY_HPP

#include "engine/math/types.hpp"
#include <array>
#include <cassert>
#include <cstdint>
#include <json/config.h>
#include <json/json.h>
#include <json/value.h>
#include <string>
#include <sys/types.h>
#include <utility>
#include <vector>

#pragma region MACROS
// Para añadir una interfaz a las clases parseables en vez de una herencia
// abstract

#define JSON_PARSE_DECL(TYPE)                                                  \
  Json::Value ToJson() const;                                                  \
  void FromJson(const Json::Value &jsonObject);

// Expand this MACRO to implement
#define JSON_PARSE_IMPL(TYPE)                                                  \
  Json::Value TYPE::ToJson() const {                                           \
    Json::Value jsonObject = Json::Value(Json::objectValue);                   \
    return jsonObject;                                                         \
  }                                                                            \
  void TYPE::FromJson(const Json::Value &jsonObject) {                         \
    /*TODO: implement read parse*/                                             \
  }

#define JSON_FILE_IO_DECL(TYPE)                                                \
  bool ToFile(const char *path) const;                                         \
  bool FromFile(const char *path);

#define JSON_FILE_IO_IMPL(TYPE)                                                \
  bool TYPE::ToFile(const char *path) const {                                  \
    Json::Value jsonObject = Json::Value(Json::objectValue);                   \
    /*TODO: implement me*/                                                     \
    return JsonUtility::ToFile(path, jsonObject);                              \
  }                                                                            \
  bool TYPE::FromFile(const char *path) {                                      \
    Json::Value jsonObject = JsonUtility::FromFile(path);                      \
    if (jsonObject.isNull())                                                   \
      return false; /*TODO: implement me*/                                     \
    return true;                                                               \
  }

#pragma endregion

namespace Engine::JsonUtility {
#pragma region TO JSON

Json::Value ToJson(const bool &object);
Json::Value ToJson(const int8_t &object);
Json::Value ToJson(const uint8_t &object);
Json::Value ToJson(const int16_t &object);
Json::Value ToJson(const uint16_t &object);
Json::Value ToJson(const int32_t &object);
Json::Value ToJson(const uint32_t &object);
Json::Value ToJson(const int64_t &object);
Json::Value ToJson(const uint64_t &object);
Json::Value ToJson(const float &object);
Json::Value ToJson(const double &object);
Json::Value ToJson(const std::string &object);
Json::Value ToJson(const vec2 &object);
Json::Value ToJson(const ivec2 &object);
Json::Value ToJson(const vec3 &object);
Json::Value ToJson(const vec4 &object);

template <typename T> Json::Value ToJson(const T &object);
template <typename A, typename B>
Json::Value ToJson(const std::pair<A, B> &object);
template <typename T, typename A = std::allocator<T>>
Json::Value ToJson(const std::vector<T, A> &object);
template <typename T, size_t N>
Json::Value ToJson(const std::array<T, N> &object);

template <typename T> Json::Value ToJson(const T &object) {
  return object.ToJson();
}
template <typename A, typename B>
Json::Value ToJson(const std::pair<A, B> &object) {
  Json::Value jsonObject = Json::Value(Json::arrayValue);
  jsonObject.resize(2);
  jsonObject[0] = ToJson(object.first);
  jsonObject[1] = ToJson(object.second);
  return jsonObject;
}
template <typename T, typename A>
Json::Value ToJson(const std::vector<T, A> &object) {
  Json::Value jsonObject = Json::Value(Json::arrayValue);
  jsonObject.resize(object.size());
  for (int i = 0; i < (int)object.size(); ++i) {
    jsonObject[i] = ToJson(object[i]);
  }
  return jsonObject;
}
template <typename T, size_t N>
Json::Value ToJson(const std::array<T, N> &object) {
  Json::Value jsonObject = Json::Value(Json::arrayValue);
  jsonObject.resize(object.size());
  for (int i = 0; i < (int)object.size(); ++i) {
    jsonObject[i] = ToJson(object[i]);
  }
  return jsonObject;
}

#pragma endregion

#pragma region FROM JSON

void FromJson(const Json::Value &jsonObject, bool *object);
void FromJson(const Json::Value &jsonObject, int8_t *object);
void FromJson(const Json::Value &jsonObject, uint8_t *object);
void FromJson(const Json::Value &jsonObject, int16_t *object);
void FromJson(const Json::Value &jsonObject, uint16_t *object);
void FromJson(const Json::Value &jsonObject, int32_t *object);
void FromJson(const Json::Value &jsonObject, uint32_t *object);
void FromJson(const Json::Value &jsonObject, int64_t *object);
void FromJson(const Json::Value &jsonObject, uint64_t *object);
void FromJson(const Json::Value &jsonObject, float *object);
void FromJson(const Json::Value &jsonObject, double *object);
void FromJson(const Json::Value &jsonObject, std::string *object);
void FromJson(const Json::Value &jsonObject, vec2 *object);
void FromJson(const Json::Value &jsonObject, ivec2 *object);
void FromJson(const Json::Value &jsonObject, vec3 *object);
void FromJson(const Json::Value &jsonObject, vec4 *object);

template <typename T> void FromJson(const Json::Value &jsonObject, T *object);
template <typename A, typename B>
void FromJson(const Json::Value &jsonObject, std::pair<A, B> *object);
template <typename T, typename A = std::allocator<T>>
void FromJson(const Json::Value &jsonObject, std::vector<T, A> *object);
template <typename T, size_t N>
void FromJson(const Json::Value &jsonObject, std::array<T, N> *object);

template <typename T> void FromJson(const Json::Value &jsonObject, T *object) {
  object->FromJson(jsonObject);
}
template <typename A, typename B>
void FromJson(const Json::Value &jsonObject, std::pair<A, B> *object) {
  FromJson(jsonObject[0], &object->first);
  FromJson(jsonObject[1], &object->second);
}
template <typename T, typename A>
void FromJson(const Json::Value &jsonObject, std::vector<T, A> *object) {
  size_t arraySize = jsonObject.size();
  object->clear();
  object->resize(arraySize);
  for (int i = 0; i < arraySize; ++i) {
    const Json::Value &jsonArrayElement = jsonObject[i];
    T arrayElement;
    FromJson(jsonArrayElement, &arrayElement);
    (*object)[i] = arrayElement;
  }
}
template <typename T, size_t N>
void FromJson(const Json::Value &jsonObject, std::array<T, N> *object) {
  size_t arraySize = jsonObject.size();
  assert(arraySize == N);
  for (int i = 0; i < arraySize; ++i) {
    const Json::Value &jsonArrayElement = jsonObject[i];
    T arrayElement;
    FromJson(jsonArrayElement, &arrayElement);
    (*object)[i] = std::move(arrayElement);
  }
}
#pragma endregion

#pragma region FILE IO
Json::Value FromFile(const char *path); // FromJson JSON from file
bool ToFile(const char *path,
            const Json::Value &jsonObject); // ToJson JSON to file
#pragma endregion

} // namespace Engine::JsonUtility

#endif