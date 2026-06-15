#include "json_utility.hpp"
#include "engine/core/log.hpp"
#include "engine/graphics/color.hpp"
#include <filesystem>
#include <fstream>
#include <json/reader.h>
#include <json/value.h>

namespace Engine::JsonUtility {

#pragma region TO JSON
Json::Value ToJson(const bool &object) { return Json::Value(object); }
Json::Value ToJson(const int8_t &object) { return Json::Value(object); }
Json::Value ToJson(const uint8_t &object) { return Json::Value(object); }
Json::Value ToJson(const int16_t &object) { return Json::Value(object); }
Json::Value ToJson(const uint16_t &object) { return Json::Value(object); }
Json::Value ToJson(const int32_t &object) { return Json::Value(object); }
Json::Value ToJson(const uint32_t &object) { return Json::Value(object); }
Json::Value ToJson(const int64_t &object) { return Json::Value(object); }
Json::Value ToJson(const uint64_t &object) { return Json::Value(object); }
Json::Value ToJson(const float &object) { return Json::Value(object); }
Json::Value ToJson(const double &object) { return Json::Value(object); }
Json::Value ToJson(const std::string &object) { return Json::Value(object); }
Json::Value ToJson(const vec2 &object) {
  Json::Value jsonObject = Json::Value(Json::arrayValue);
  jsonObject.append(Json::Value(object.x));
  jsonObject.append(Json::Value(object.y));
  return jsonObject;
}
Json::Value ToJson(const vec3 &object) {
  Json::Value jsonObject = Json::Value(Json::arrayValue);
  jsonObject.append(Json::Value(object.x));
  jsonObject.append(Json::Value(object.y));
  jsonObject.append(Json::Value(object.z));
  return jsonObject;
}
Json::Value ToJson(const vec4 &object) {
  Json::Value jsonObject = Json::Value(Json::arrayValue);
  jsonObject.append(Json::Value(object.x));
  jsonObject.append(Json::Value(object.y));
  jsonObject.append(Json::Value(object.z));
  jsonObject.append(Json::Value(object.w));
  return jsonObject;
}

#pragma endregion

#pragma region FROM JSON
void FromJson(const Json::Value &jsonObject, bool *object) {
  *object = jsonObject.as<bool>();
}
void FromJson(const Json::Value &jsonObject, int8_t *object) {
  *object = jsonObject.as<Json::Int>();
}
void FromJson(const Json::Value &jsonObject, uint8_t *object) {
  *object = jsonObject.as<Json::UInt>();
}
void FromJson(const Json::Value &jsonObject, int16_t *object) {
  *object = jsonObject.as<Json::Int>();
}
void FromJson(const Json::Value &jsonObject, uint16_t *object) {
  *object = jsonObject.as<Json::UInt>();
}
void FromJson(const Json::Value &jsonObject, int32_t *object) {
  *object = jsonObject.as<Json::Int>();
}
void FromJson(const Json::Value &jsonObject, uint32_t *object) {
  *object = jsonObject.as<Json::UInt>();
}
void FromJson(const Json::Value &jsonObject, int64_t *object) {
  *object = jsonObject.as<Json::Int64>();
}
void FromJson(const Json::Value &jsonObject, uint64_t *object) {
  *object = jsonObject.as<Json::UInt64>();
}
void FromJson(const Json::Value &jsonObject, float *object) {
  *object = jsonObject.as<float>();
}
void FromJson(const Json::Value &jsonObject, double *object) {
  *object = jsonObject.as<double>();
}
void FromJson(const Json::Value &jsonObject, std::string *object) {
  *object = jsonObject.as<std::string>();
}
void FromJson(const Json::Value &jsonObject, vec2 *object) {
  object->x = jsonObject[0].as<float>();
  object->y = jsonObject[1].as<float>();
}
void FromJson(const Json::Value &jsonObject, vec3 *object) {
  object->x = jsonObject[0].as<float>();
  object->y = jsonObject[1].as<float>();
  object->z = jsonObject[2].as<float>();
}
void FromJson(const Json::Value &jsonObject, vec4 *object) {
  object->x = jsonObject[0].as<float>();
  object->y = jsonObject[1].as<float>();
  object->z = jsonObject[2].as<float>();
  object->w = jsonObject[3].as<float>();
}
void FromJson(const Json::Value &jsonObject, Color *object) {
  object->r = jsonObject[0].as<Json::UInt>();
  object->g = jsonObject[1].as<Json::UInt>();
  object->b = jsonObject[2].as<Json::UInt>();
  object->a = jsonObject[3].as<Json::UInt>();
}
#pragma endregion

#pragma region FILE IO
// ToJson JSON to file
bool ToFile(const char *path, const Json::Value &jsonObject) {
  namespace fs = std::filesystem;
  const fs::path filePath = path;
  const fs::path dirPath = filePath.parent_path();
  if (!fs::exists(dirPath))
    fs::create_directory(dirPath);
  const std::string str = jsonObject.toStyledString();
  std::ofstream file(filePath, std::ios::trunc | std::ios::out);
  if (file.is_open()) {
    file << str;
    file.close();
    Log(LOG_ERROR, "[JsonUtility::ToFile] path: '%s' - SUCCESS", path);
    return true;
  } else
    Log(LOG_ERROR, "[JsonUtility::ToFile] path: '%s' - FAIL", path);

  return false;
}

// FromJson JSON from file
Json::Value FromFile(const char *path) {
  namespace fs = std::filesystem;
  const fs::path filePath = path;
  std::ifstream file(path, std::ios::in);
  if (!file.is_open()) {
    Log(LOG_ERROR, "[JsonUtility::FromFile] path: '%s' - FAIL", path);
    return Json::Value(Json::nullValue);
  }
  std::string fileData, line;
  fileData.reserve(file.tellg());
  while (std::getline(file, line))
    fileData.append(line);
  file.close();

  Json::Value jsonObject;
  Json::Reader jsonReader;
  bool success = jsonReader.parse(fileData, jsonObject, true);
  if (!success) {
    Log(LOG_ERROR, "[JsonUtility::FromFile] path: '%s' - %s", path,
        jsonReader.getFormattedErrorMessages().c_str());
    return Json::Value(Json::nullValue);
  }
  return jsonObject;
}
#pragma endregion
} // namespace Engine::JsonUtility
