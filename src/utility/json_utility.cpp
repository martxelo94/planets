#include "json_utility.hpp"
#include <json/reader.h>
#include <json/value.h>
#include <raylib.h>

#pragma region FILE IO
namespace JsonUtility {

// ToJson JSON to file
bool ToFile(const char *path, const Json::Value &jsonObject) {
  const char *dirPath = GetDirectoryPath(path);
  if (!DirectoryExists(dirPath))
    MakeDirectory(dirPath);
  std::string str = jsonObject.toStyledString();
  bool success = SaveFileText(path, (char *)str.c_str());
  TraceLog(success ? LOG_INFO : LOG_ERROR,
           "[JsonUtility::ToFile] path: '%s' - %s", path,
           success ? "SUCCESS" : "FAIL");
  return success;
}

// FromJson JSON from file
Json::Value FromFile(const char *path) {
  char *fileData = LoadFileText(path);
  TraceLog(fileData != NULL ? LOG_INFO : LOG_ERROR,
           "[JsonUtility::FromFile] path: '%s' - %s", path,
           fileData != NULL ? "SUCCESS" : "FAIL");
  if (fileData == NULL)
    return Json::Value(Json::nullValue);
  Json::Value jsonObject;
  Json::Reader jsonReader;
  bool success = jsonReader.parse(fileData, jsonObject, true);
  UnloadFileText(fileData);
  if (!success) {
    TraceLog(LOG_ERROR, "[JsonUtility::FromFile] path: '%s' - %s", path,
             jsonReader.getFormattedErrorMessages().c_str());
    return Json::Value(Json::nullValue);
  }
  return jsonObject;
}
} // namespace JsonUtility

#pragma endregion
