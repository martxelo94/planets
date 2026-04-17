#include "json_utility.hpp"
#include <json-c/json_object.h>

#include <json-c/json_tokener.h>
#include <raylib.h>

namespace JsonUtility {

void Load(json_object *jsonObject, int *object) {
  *object = json_object_get_int(jsonObject);
}
void Load(json_object *jsonObject, float *object) {
  *object = json_object_get_double(jsonObject);
}
void Load(json_object *jsonObject, std::string *object) {
  *object = json_object_get_string(jsonObject);
}

json_object *Save(int object) { return json_object_new_int(object); }
json_object *Save(float object) { return json_object_new_double(object); }
json_object *Save(const std::string &object) {
  return json_object_new_string(object.c_str());
}
json_object *Save(const char *object) { return json_object_new_string(object); }

// Load JSON from file
json_object *FromFile(const char *path) {
  char *fileData = LoadFileText(path);
  TraceLog(fileData != NULL? LOG_INFO : LOG_ERROR, "[JsonUtility::FromFile] path: '%s' - %s", path,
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
// Save JSON to file
bool ToFile(const char *path, json_object *jsonObject) {
    const char *str = json_object_to_json_string(jsonObject);
    bool success = SaveFileText(path, (char*)str);
    TraceLog(success? LOG_INFO : LOG_ERROR, "[JsonUtilit::ToFile] path: '%s' - %s", path, success? "SUCCESS": "FAIL");
    return success;
}

} // namespace JsonUtility