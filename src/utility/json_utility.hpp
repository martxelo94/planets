#ifndef JSON_UTILITY_HPP
#define JSON_UTILITY_HPP

#include <array>
#include <cassert>
#include <jsoncpp.hpp>
#include <raylib.h>
#include <string>
#include <utility>
#include <vector>

// Para añadir una interfaz a las clases parseables en vez de una herencia
// abstract
#define JSON_PARSE_DECL(TYPE)                                                  \
  void FromJson(json_object *jsonObject);                                      \
  json_object *ToJson() const;

#define JSON_PARSE_IMPL(TYPE)                                                  \
  void TYPE::FromJson(json_object *jsonObject) {}                              \
  json_object *TYPE::ToJson() const {}

#define JSON_PARSE_C_DECL(TYPE) \
namespace JsonUtility {         \
 void FromJson(json_object* jsonObject, TYPE * object); \
 json_object* ToJson(const TYPE& object);\
}
#define JSON_PARSE_C_IMPL(TYPE)  \
void JsonUtility::FromJson(json_object* jsonObject, TYPE * object) { object->FromJson(jsonObject);}\
json_object* JsonUtility::ToJson(const TYPE& object){ return object.ToJson(); }

#define JSON_FILE_IO_DECL(TYPE)                                                \
  bool FromFile(const char *path);                                             \
  bool ToFile(const char *path) const;

#define JSON_FILE_IO_IMPL(TYPE)                                                \
  bool TYPE::FromFile(const char *path) {}                                     \
  bool TYPE::ToFile(const char *path) const {}

namespace JsonUtility {
#pragma region FromJson
void FromJson(json_object *jsonObject, bool *object);
void FromJson(json_object *jsonObject, short *object);
void FromJson(json_object *jsonObject, int *object);
void FromJson(json_object *jsonObject, long int *object);
void FromJson(json_object *jsonObject, float *object);
void FromJson(json_object *jsonObject, std::string *string);
void FromJson(json_object *jsonObject, Vector2 *object);
void FromJson(json_object *jsonObject, Vector3 *object);
void FromJson(json_object *jsonObject, Camera3D *object);

template <typename T, typename A>
void FromJson(json_object *jsonObject, std::vector<T, A> *object) {
  size_t arraySize = json_object_array_length(jsonObject);
  object->reserve(arraySize);
  for (int i = 0; i < arraySize; ++i) {
    json_object *jsonArrayElement = json_object_array_get_idx(jsonObject, i);
    T arrayElement;
    FromJson(jsonArrayElement, &arrayElement);
    object->push_back(arrayElement);
  }
}
template <typename T, int N>
void FromJson(json_object *jsonObject, std::array<T, N> *object) {
  size_t arraySize = json_object_array_length(jsonObject);
  assert(arraySize == N);
  for (int i = 0; i < arraySize; ++i) {
    json_object *jsonArrayElement = json_object_array_get_idx(jsonObject, i);
    T arrayElement;
    FromJson(jsonArrayElement, &arrayElement);
    (*object)[i] = std::move(arrayElement);
  }
}
template <typename T>
void FromJson(json_object *jsonObject, const char *key, T *object) {
  json_object *jsonEntry = json_object_object_get(jsonObject, key);
  FromJson(jsonEntry, object);
}
// template <typename T, typename A>
// void FromJson(json_object *jsonObject, const char *key, std::vector<T, A> *object) {
//   json_object *jsonEntry = json_object_object_get(jsonObject, key);
//   FromJson<T, A>(jsonEntry, object);
// }

// template <typename T, int N>
// void FromJson(json_object *jsonObject, const char *key, std::array<T, N> *object) {
//   json_object *jsonEntry = json_object_object_get(jsonObject, key);
//   FromJson<T, N>(jsonEntry, object);
// }

#pragma endregion

#pragma region ToJson
json_object *ToJson(const bool &object);
json_object *ToJson(const short &object);
json_object *ToJson(const int &object);
json_object *ToJson(const long int &object);
json_object *ToJson(const float &object);
json_object *ToJson(const std::string &object);
json_object *ToJson(const char *object);
json_object *ToJson(const Vector2 &object);
json_object *ToJson(const Vector3 &object);
json_object *ToJson(const Camera3D &object);

template <typename T, typename A> json_object *ToJson(const std::vector<T, A> &object) {
  json_object *jsonObject = json_object_new_array();
  for (int i = 0; i < object.size(); ++i) {
    json_object *jsonArrayElement = ToJson(object[i]);
    json_object_array_add(jsonObject, jsonArrayElement);
  }
  return jsonObject;
}
template <typename T, int N>
json_object *ToJson(const std::array<T, N> &object) {
  json_object *jsonObject = json_object_new_array();
  for (int i = 0; i < object.size(); ++i) {
    json_object *jsonArrayElement = ToJson(object[i]);
    json_object_array_add(jsonObject, jsonArrayElement);
  }
  return jsonObject;
}
// template <typename T, typename A>
// void ToJson(json_object *jsonObject, const char *key,
//             const std::vector<T, A> &object) {
//   json_object *jsonEntry = ToJson<T, A>(object);
//   json_object_object_add(jsonObject, key, jsonEntry);
// }
// template <typename T, int N>
// void ToJson(json_object *jsonObject, const char *key,
//             const std::array<T, N> &object) {
//   json_object *jsonEntry = ToJson<T, N>(object);
//   json_object_object_add(jsonObject, key, jsonEntry);
// }
template <typename T>
void ToJson(json_object *jsonObject, const char *key, const T &object) {
  json_object *jsonEntry = ToJson(object);
  json_object_object_add(jsonObject, key, jsonEntry);
}
#pragma endregion

#pragma region FILE IO
json_object *FromFile(const char *path); // FromJson JSON from file
bool ToFile(const char *path, json_object *jsonObject); // ToJson JSON to file
#pragma endregion

} // namespace JsonUtility

#endif