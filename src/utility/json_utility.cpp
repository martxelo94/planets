#include "json_utility.hpp"
#include <json-c/json_object.h>

#include <json-c/json_tokener.h>
#include <raylib.h>

namespace JsonUtility
{

#pragma region LOAD
  void Load(json_object *jsonObject, short *object)
  {
    *object = json_object_get_int(jsonObject);
  }
  void Load(json_object *jsonObject, int *object)
  {
    *object = json_object_get_int(jsonObject);
  }
  void Load(json_object *jsonObject, long int *object)
  {
    *object = json_object_get_int64(jsonObject);
  }
  void Load(json_object *jsonObject, float *object)
  {
    *object = json_object_get_double(jsonObject);
  }
  void Load(json_object *jsonObject, std::string *object)
  {
    *object = json_object_get_string(jsonObject);
  }

  void Load(json_object *jsonObject, Vector2 *object)
  {
    json_object *jsonElement = json_object_array_get_idx(jsonObject, 0);
    object->x = json_object_get_double(jsonElement);
    jsonElement = json_object_array_get_idx(jsonElement, 1);
    object->y = json_object_get_double(jsonElement);
  }

  void Load(json_object *jsonObject, Vector3 *object)
  {
    json_object *jsonElement = json_object_array_get_idx(jsonObject, 0);
    object->x = json_object_get_double(jsonElement);
    jsonElement = json_object_array_get_idx(jsonElement, 1);
    object->y = json_object_get_double(jsonElement);
    jsonElement = json_object_array_get_idx(jsonElement, 2);
    object->z = json_object_get_double(jsonElement);
  }
#pragma endregion

#pragma region SAVE

  json_object *Save(short object)
  {
    return json_object_new_int(object);
  }

  json_object *Save(int object) { return json_object_new_int(object); }
  json_object *Save(long int object)
  {
    return json_object_new_int64(object);
  }
  json_object *Save(float object) { return json_object_new_double(object); }
  json_object *Save(const std::string &object)
  {
    return json_object_new_string(object.c_str());
  }
  json_object *Save(const char *object) { return json_object_new_string(object); }

  json_object *Save(const Vector2 &object)
  {
    json_object *jsonArray = json_object_new_array_ext(2);
    json_object *jsonElement = json_object_new_double(object.x);
    json_object_array_add(jsonArray, jsonElement);
    jsonElement = json_object_new_double(object.y);
    json_object_array_add(jsonArray, jsonElement);
    return jsonArray;
  }

  json_object *Save(const Vector3 &object)
  {
    json_object *jsonArray = json_object_new_array_ext(3);
    json_object *jsonElement = json_object_new_double(object.x);
    json_object_array_add(jsonArray, jsonElement);
    jsonElement = json_object_new_double(object.y);
    json_object_array_add(jsonArray, jsonElement);
    jsonElement = json_object_new_double(object.z);
    json_object_array_add(jsonArray, jsonElement);
    return jsonArray;
  }
#pragma endregion

#pragma region FILE IO
  // Load JSON from file
  json_object *FromFile(const char *path)
  {
    char *fileData = LoadFileText(path);
    TraceLog(fileData != NULL ? LOG_INFO : LOG_ERROR, "[JsonUtility::FromFile] path: '%s' - %s", path,
             fileData != NULL ? "SUCCESS" : "FAIL");
    if (fileData == NULL)
      return NULL;
    json_tokener_error errorType;
    json_object *jsonObject = json_tokener_parse_verbose(fileData, &errorType);
    UnloadFileText(fileData);
    if (jsonObject == NULL)
    {
      TraceLog(LOG_ERROR, "[JsonUtility::FromFile] path: '%s' - %s", path,
               json_tokener_error_desc(errorType));
      return NULL;
    }
    return jsonObject;
  }
  // Save JSON to file
  bool ToFile(const char *path, json_object *jsonObject)
  {
    const char *str = json_object_to_json_string(jsonObject);
    bool success = SaveFileText(path, (char *)str);
    TraceLog(success ? LOG_INFO : LOG_ERROR, "[JsonUtilit::ToFile] path: '%s' - %s", path, success ? "SUCCESS" : "FAIL");
    return success;
  }
#pragma endregion
} // namespace JsonUtility