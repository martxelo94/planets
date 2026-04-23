#ifndef JSON_UTILITY_HPP
#define JSON_UTILITY_HPP

#include "../definitions.h"
#include <array>
#include <cassert>
#include <cstdint>
#include <json/json.h>
#include <json/value.h>
#include <raylib.h>
#include <string>
#include <utility>
#include <vector>

// Para añadir una interfaz a las clases parseables en vez de una herencia
// abstract

#define JSON_PARSE_DECL(TYPE)                                                  \
  Json::Value ToJson() const;                                                  \
  void FromJson(const Json::Value &jsonObject);

// Expand this MACRO to implement
#define JSON_PARSE_IMPL(TYPE)                                                  \
  Json::Value TYPE::ToJson() const {                                           \
    Json::Value jsonObject; /*TODO: implement write parse*/                    \
    return jsonObject;                                                         \
  }                                                                            \
  void TYPE::FromJson(const Json::Value &jsonObject) {                         \
    /*TODO: implement read parse*/                                             \
  }

#define JSON_FILE_IO_DECL(TYPE)                                                \
  bool ToFile(const char *path) const;                                         \
  bool FromFile(const char *path);

#define JSON_FILE_IO_IMPL(TYPE)                                                \
  bool TYPE::ToFile(const char *path) const {}                                 \
  bool TYPE::FromFile(const char *path) {}

namespace JsonUtility {
#pragma region ToJson

template <typename T> inline Json::Value ToJson(const T &object){
  return object.ToJson();
}
template <typename T, typename A>
Json::Value ToJson(const std::vector<T, A> &object) {
  Json::Value jsonObject = Json::Value(Json::arrayValue);
  jsonObject.resize(object.size());
  for (int i = 0; i < object.size(); ++i) {
    Json::Value jsonArrayElement = ToJson(object[i]);
    jsonObject.append(jsonArrayElement);
  }
  return jsonObject;
}
template <typename T, size_t N>
Json::Value ToJson(const std::array<T, N> &object) {
  Json::Value jsonObject = Json::Value(Json::arrayValue);
  jsonObject.resize(object.size());
  for (int i = 0; i < object.size(); ++i) {
    Json::Value jsonArrayElement = ToJson(object[i]);
    jsonObject.append(jsonArrayElement);
  }
  return jsonObject;
}

template<>inline Json::Value ToJson(const bool &object) {
  return Json::Value(object);
}
template<>inline Json::Value ToJson(const short &object) {
  return Json::Value(object);
}
template<>inline Json::Value ToJson(const int &object) {
  return Json::Value(object);
}
template<>inline Json::Value ToJson(const long int &object) {
  return Json::Value(object);
}
template<>inline Json::Value ToJson(const float &object) {
  return Json::Value(object);
}
template<>inline Json::Value ToJson(const std::string &object) {
  return Json::Value(object);
}
template<>inline Json::Value ToJson(const Vector2 &object) {
  Json::Value jsonObject = Json::Value(Json::arrayValue);
  jsonObject.append(Json::Value(object.x));
  jsonObject.append(Json::Value(object.y));
  return jsonObject;
}
template<>inline Json::Value ToJson(const Vector3 &object) {
  Json::Value jsonObject = Json::Value(Json::arrayValue);
  jsonObject.append(Json::Value(object.x));
  jsonObject.append(Json::Value(object.y));
  jsonObject.append(Json::Value(object.z));
  return jsonObject;
}

template<>inline Json::Value ToJson(const Camera3D &object) {
  Json::Value jsonObject = Json::Value(Json::objectValue);
  jsonObject[VAR_NAME(position)] = ToJson(object.position);
  jsonObject[VAR_NAME(target)] = ToJson(object.target);
  jsonObject[VAR_NAME(up)] = ToJson(object.up);
  jsonObject[VAR_NAME(target)] = ToJson(object.target);
  jsonObject[VAR_NAME(fovy)] = ToJson(object.fovy);
  jsonObject[VAR_NAME(projection)] = ToJson(object.projection);
  return jsonObject;
}

#pragma endregion

#pragma region 

template <typename T>
inline void FromJson(const Json::Value &jsonObject, T *object) {
  object->FromJson(jsonObject);
}

template <typename T, typename A>
void FromJson(const Json::Value &jsonObject, std::vector<T, A> *object) {
  size_t arraySize = jsonObject.size();
  object->reserve(arraySize);
  for (int i = 0; i < arraySize; ++i) {
    const Json::Value &jsonArrayElement = jsonObject[i];
    T arrayElement;
    FromJson(jsonArrayElement, &arrayElement);
    object->push_back(arrayElement);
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

template<>inline void FromJson(const Json::Value &jsonObject, bool *object) {
  *object = jsonObject.as<bool>();
}
template<>inline void FromJson(const Json::Value &jsonObject, short *object) {
  *object = jsonObject.as<int>();
}
template<>inline void FromJson(const Json::Value &jsonObject, int *object) {
  *object = jsonObject.as<int>();
}
template<>inline void FromJson(const Json::Value &jsonObject, int64_t *object) {
  *object = jsonObject.as<int64_t>();
}
template<>inline void FromJson(const Json::Value &jsonObject, float *object) {
  *object = jsonObject.as<float>();
}
template<>inline void FromJson(const Json::Value &jsonObject, std::string *object) {
  *object = jsonObject.as<std::string>();
}
template<>inline void FromJson(const Json::Value &jsonObject, Vector2 *object) {
  object->x = jsonObject[0].as<float>();
  object->y = jsonObject[1].as<float>();
}
template<>inline void FromJson(const Json::Value &jsonObject, Vector3 *object) {
  object->x = jsonObject[0].as<float>();
  object->y = jsonObject[1].as<float>();
  object->z = jsonObject[1].as<float>();
}
template<>inline void FromJson(const Json::Value &jsonObject, Camera3D *object) {
  FromJson(jsonObject[VAR_NAME(position)], &object->position);
  FromJson(jsonObject[VAR_NAME(target)], &object->target);
  FromJson(jsonObject[VAR_NAME(up)], &object->up);
  FromJson(jsonObject[VAR_NAME(target)], &object->target);
  FromJson(jsonObject[VAR_NAME(fovy)], &object->fovy);
  FromJson(jsonObject[VAR_NAME(projection)], &object->projection);
}

#pragma endregion

#pragma region FILE IO
Json::Value FromFile(const char *path); // FromJson JSON from file
bool ToFile(const char *path,
            const Json::Value &jsonObject); // ToJson JSON to file
#pragma endregion

} // namespace JsonUtility

#endif