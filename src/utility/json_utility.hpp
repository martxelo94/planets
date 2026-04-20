#ifndef JSON_UTILITY_HPP
#define JSON_UTILITY_HPP

#include <json-c/json.h>
#include <string>
#include <vector>
#include <array>
#include <utility>
#include <cassert>

// Para añadir una interfaz a las clases parseables en vez de una herencia abstract
#define JSON_PARSE_DECL(TYPE)                         \
  namespace JsonUtility                               \
  {                                                   \
    void Load(json_object *jsonObject, TYPE *object); \
    json_object *Save(const TYPE &object);            \
  }

#define JSON_PARSE_IMPL(TYPE)                                      \
  void JsonUtility::Load(json_object *jsonObject, TYPE *object) {} \
  json_object *JsonUtility::Save(const TYPE &object) {}

#define JSON_FILE_IO_DECL(TYPE)    \
  bool FromFile(const char *path); \
  bool ToFile(const char *path) const;

#define JSON_FILE_IO_IMPL(TYPE)            \
  bool TYPE::FromFile(const char *path) {} \
  bool TYPE::ToFile(const char *path) const {}

namespace JsonUtility
{
  template <typename T>
  void Load(json_object *jsonObject, const char *key, T *object)
  {
    json_object *jsonEntry = json_object_object_get(jsonObject, key);
    Load(jsonEntry, object);
  }

  template <typename T>
  void Load(json_object *jsonObject, std::vector<T> *object)
  {
    int arraySize = json_object_array_length(jsonObject);
    object->reserve(arraySize);
    for (int i = 0; i < arraySize; ++i)
    {
      json_object *jsonArrayElement = json_object_array_get_idx(jsonObject, i);
      T arrayElement;
      Load(jsonArrayElement, &arrayElement);
      object->push_back(arrayElement);
    }
  }
  template <typename T, int N>
  void Load(json_object *jsonObject, std::array<T, N> *object)
  {
    int arraySize = json_object_array_length(jsonObject);
    assert(arraySize == N);
    for (int i = 0; i < arraySize; ++i)
    {
      json_object *jsonArrayElement = json_object_array_get_idx(jsonObject, i);
      T arrayElement;
      Load(jsonArrayElement, &arrayElement);
      *(object + i) = std::move(arrayElement);
    }
  }
  void Load(json_object *jsonObject, int *object);
  void Load(json_object *jsonObject, float *object);
  void Load(json_object *jsonObject, std::string *string);

  template <typename T>
  void Save(json_object *jsonObject, const char *key, const T &object)
  {
    json_object *jsonEntry = Save(object);
    json_object_object_add(jsonObject, key, jsonEntry);
  }
  template <typename T>
  json_object *Save(const std::vector<T> &object)
  {
    json_object *jsonObject = json_object_new_array();
    for (int i = 0; i < object.size(); ++i)
    {
      json_object *jsonArrayElement = Save(object[i]);
      json_object_array_add(jsonObject, jsonArrayElement);
    }
    return jsonObject;
  }
  json_object *Save(int object);
  json_object *Save(float object);
  json_object *Save(const std::string &object);
  json_object *Save(const char *object);

  json_object *FromFile(const char *path);                // Load JSON from file
  bool ToFile(const char *path, json_object *jsonObject); // Save JSON to file

} // namespace JsonUtility

#endif