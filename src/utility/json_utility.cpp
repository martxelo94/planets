#include "json_utility.hpp"
#include "../definitions.h"
#include <json-c/json_object.h>

#include <json-c/json_tokener.h>
#include <raylib.h>

namespace JsonUtility {

#pragma region FromJson
void FromJson(json_object *jsonObject, bool *object) {
  *object = json_object_get_boolean(jsonObject);
}
void FromJson(json_object *jsonObject, short *object) {
  *object = json_object_get_int(jsonObject);
}
void FromJson(json_object *jsonObject, int *object) {
  *object = json_object_get_int(jsonObject);
}
void FromJson(json_object *jsonObject, long int *object) {
  *object = json_object_get_int64(jsonObject);
}
void FromJson(json_object *jsonObject, float *object) {
  *object = json_object_get_double(jsonObject);
}
void FromJson(json_object *jsonObject, std::string *object) {
  *object = json_object_get_string(jsonObject);
}
void FromJson(json_object *jsonObject, Vector2 *object) {
  json_object *jsonElement = json_object_array_get_idx(jsonObject, 0);
  object->x = json_object_get_double(jsonElement);
  jsonElement = json_object_array_get_idx(jsonElement, 1);
  object->y = json_object_get_double(jsonElement);
}
void FromJson(json_object *jsonObject, Vector3 *object) {
  json_object *jsonElement = json_object_array_get_idx(jsonObject, 0);
  object->x = json_object_get_double(jsonElement);
  jsonElement = json_object_array_get_idx(jsonElement, 1);
  object->y = json_object_get_double(jsonElement);
  jsonElement = json_object_array_get_idx(jsonElement, 2);
  object->z = json_object_get_double(jsonElement);
}
void FromJson(json_object *jsonObject, Camera3D *object) {
  FromJson(jsonObject, VAR_NAME(position), &object->position);
  FromJson(jsonObject, VAR_NAME(target), &object->target);
  FromJson(jsonObject, VAR_NAME(up), &object->up);
  FromJson(jsonObject, VAR_NAME(target), &object->target);
  FromJson(jsonObject, VAR_NAME(fovy), &object->fovy);
  FromJson(jsonObject, VAR_NAME(projection), &object->projection);
}
#pragma endregion

#pragma region ToJson
json_object *ToJson(const bool& object) { return json_object_new_boolean(object); }
json_object *ToJson(const short& object) { return json_object_new_int(object); }
json_object *ToJson(const int& object) { return json_object_new_int(object); }
json_object *ToJson(const long int& object) { return json_object_new_int64(object); }
json_object *ToJson(const float& object) { return json_object_new_double(object); }
json_object *ToJson(const std::string &object) {
  return json_object_new_string(object.c_str());
}
json_object *ToJson(const char *object) {
  return json_object_new_string(object);
}

json_object *ToJson(const Vector2 &object) {
  json_object *jsonArray = json_object_new_array_ext(2);
  json_object *jsonElement = json_object_new_double(object.x);
  json_object_array_add(jsonArray, jsonElement);
  jsonElement = json_object_new_double(object.y);
  json_object_array_add(jsonArray, jsonElement);
  return jsonArray;
}

json_object *ToJson(const Vector3 &object) {
  json_object *jsonArray = json_object_new_array_ext(3);
  json_object *jsonElement = json_object_new_double(object.x);
  json_object_array_add(jsonArray, jsonElement);
  jsonElement = json_object_new_double(object.y);
  json_object_array_add(jsonArray, jsonElement);
  jsonElement = json_object_new_double(object.z);
  json_object_array_add(jsonArray, jsonElement);
  return jsonArray;
}

json_object *ToJson(const Camera3D &object) {
  json_object *jsonObject = json_object_new_object();
  ToJson(jsonObject, VAR_NAME(position), object.position);
  ToJson(jsonObject, VAR_NAME(target), object.target);
  ToJson(jsonObject, VAR_NAME(up), object.up);
  ToJson(jsonObject, VAR_NAME(target), object.target);
  ToJson(jsonObject, VAR_NAME(fovy), object.fovy);
  ToJson(jsonObject, VAR_NAME(projection), object.projection);
  return jsonObject;
}
#pragma endregion

#pragma region FILE IO
// FromJson JSON from file
json_object *FromFile(const char *path) {
  char *fileData = LoadFileText(path);
  TraceLog(fileData != NULL ? LOG_INFO : LOG_ERROR,
           "[JsonUtility::FromFile] path: '%s' - %s", path,
           fileData != NULL ? "SUCCESS" : "FAIL");
  if (fileData == NULL)
    return NULL;
  json_tokener_error errorType;
  json_object *jsonObject = json_tokener_parse_verbose(fileData, &errorType);
  UnloadFileText(fileData);
  if (jsonObject == NULL) {
    TraceLog(LOG_ERROR, "[JsonUtility::FromFile] path: '%s' - %s", path,
             json_tokener_error_desc(errorType));
    return NULL;
  }
  return jsonObject;
}
// ToJson JSON to file
bool ToFile(const char *path, json_object *jsonObject) {
  const char *str = json_object_to_json_string(jsonObject);
  bool success = SaveFileText(path, (char *)str);
  TraceLog(success ? LOG_INFO : LOG_ERROR,
           "[JsonUtility::ToFile] path: '%s' - %s", path,
           success ? "SUCCESS" : "FAIL");
  return success;
}
#pragma endregion

} // namespace JsonUtility