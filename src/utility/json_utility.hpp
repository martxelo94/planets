#ifndef JSON_UTILITY_HPP
#define JSON_UTILITY_HPP

#include <json-c/json.h>
#include <json-c/json_object.h>
#include <string>
#include <vector>


// Para añadir una interfaz a las clases parseables en vez de una herencia abstract
#define JSON_PARSE_DECL(TYPE) \
void Load(json_object* jsonObject, const char *key);\
void Save(json_object* jsonObject, const char *key) const;

#define JSON_PARSE_IMPL(TYPE)\
void TYPE::Load(json_object* jsonObject, const char *key){} \
void TYPE::Save(json_object* jsonObject, const char *key) const {}

namespace JsonUtility {
template <typename T> void Load(json_object *jsonObject, const char* key, T *object) {
  json_object* jsonEntry = json_object_object_get(jsonObject, key);
  Load(jsonEntry, object);
}

template <typename T>
void Load(json_object *jsonObject, std::vector<T> *object) {
  int arraySize = json_object_array_length(jsonObject);
  object->reserve(arraySize);
  for (int i = 0; i < arraySize; ++i) {
    json_object *jsonArrayElement = json_object_array_get_idx(jsonObject, i);
    T arrayElement;
    Load(jsonArrayElement, &arrayElement);
    object->push_back(arrayElement);
  }
}
void Load(json_object *jsonObject, int *object);
void Load(json_object *jsonObject, float *object);
void Load(json_object *jsonObject, std::string *string);

template <typename T>
void Save(json_object *jsonObject, const char *key, const T &object) {
  json_object *jsonEntry = Save(object);
  json_object_object_add(jsonObject, key, jsonEntry);
}
template <typename T> json_object *Save(const std::vector<T> &object) {
  json_object *jsonObject = json_object_new_array();
  for (int i = 0; i < object.size(); ++i) {
    json_object *jsonArrayElement = Save(object[i]);
    json_object_array_add(jsonObject, jsonArrayElement);
  }
  return jsonObject;
}
json_object *Save(int object);
json_object *Save(float object);
json_object *Save(const std::string &object);
json_object *Save(const char *object);

} // namespace JsonUtility

#endif