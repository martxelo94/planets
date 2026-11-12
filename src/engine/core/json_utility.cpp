#include "json_utility.hpp"
#include "core/debug.hpp"
#include "graphics/color.hpp"
#include <filesystem>
#include <fstream>
#include <json/forwards.h>
#include <json/reader.h>
#include <json/value.h>
#include <stdexcept>

namespace Engine::JsonUtility {

typedef Json::Int Int;
typedef Json::Int64 Int64;
#if JSON_IGNORE_UNSIGNED_TYPES
typedef Json::Int UInt;
typedef Json::Int64 UInt64;
#else
typedef Json::UInt UInt;
typedef Json::UInt64 UInt64;
#endif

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
    jsonObject.resize(2);
    jsonObject[0] = Json::Value(object.x);
    jsonObject[1] = Json::Value(object.y);
    return jsonObject;
}
Json::Value ToJson(const ivec2 &object) {
    Json::Value jsonObject = Json::Value(Json::arrayValue);
    jsonObject.resize(2);
    jsonObject[0] = Json::Value(object.x);
    jsonObject[1] = Json::Value(object.y);
    return jsonObject;
}
Json::Value ToJson(const vec3 &object) {
    Json::Value jsonObject = Json::Value(Json::arrayValue);
    jsonObject.resize(3);
    jsonObject[0] = Json::Value(object.x);
    jsonObject[1] = Json::Value(object.y);
    jsonObject[2] = Json::Value(object.z);
    return jsonObject;
}
Json::Value ToJson(const vec4 &object) {
    Json::Value jsonObject = Json::Value(Json::arrayValue);
    jsonObject.resize(4);
    jsonObject[0] = Json::Value(object.x);
    jsonObject[1] = Json::Value(object.y);
    jsonObject[2] = Json::Value(object.z);
    jsonObject[3] = Json::Value(object.w);
    return jsonObject;
}

#pragma endregion

#pragma region FROM JSON
void FromJson(const Json::Value &jsonObject, bool &object) {
    object = jsonObject.as<bool>();
}
void FromJson(const Json::Value &jsonObject, int8_t &object) {
    object = jsonObject.as<Int>();
}
void FromJson(const Json::Value &jsonObject, uint8_t &object) {
    object = jsonObject.as<UInt>();
}
void FromJson(const Json::Value &jsonObject, int16_t &object) {
    object = jsonObject.as<Int>();
}
void FromJson(const Json::Value &jsonObject, uint16_t &object) {
    object = jsonObject.as<UInt>();
}
void FromJson(const Json::Value &jsonObject, int32_t &object) {
    object = jsonObject.as<Int>();
}
void FromJson(const Json::Value &jsonObject, uint32_t &object) {
    object = jsonObject.as<UInt>();
}
void FromJson(const Json::Value &jsonObject, int64_t &object) {
    object = jsonObject.as<Int64>();
}
void FromJson(const Json::Value &jsonObject, uint64_t &object) {
    object = jsonObject.as<UInt64>();
}
void FromJson(const Json::Value &jsonObject, float &object) {
    object = jsonObject.as<float>();
}
void FromJson(const Json::Value &jsonObject, double &object) {
    object = jsonObject.as<double>();
}
void FromJson(const Json::Value &jsonObject, std::string &object) {
    object = jsonObject.as<std::string>();
}
void FromJson(const Json::Value &jsonObject, vec2 &object) {
    object.x = jsonObject[0].as<float>();
    object.y = jsonObject[1].as<float>();
}
void FromJson(const Json::Value &jsonObject, ivec2 &object) {
    object.x = jsonObject[0].as<Int>();
    object.y = jsonObject[1].as<Int>();
}
void FromJson(const Json::Value &jsonObject, vec3 &object) {
    object.x = jsonObject[0].as<float>();
    object.y = jsonObject[1].as<float>();
    object.z = jsonObject[2].as<float>();
}
void FromJson(const Json::Value &jsonObject, vec4 &object) {
    object.x = jsonObject[0].as<float>();
    object.y = jsonObject[1].as<float>();
    object.z = jsonObject[2].as<float>();
    object.w = jsonObject[3].as<float>();
}
#pragma endregion

#pragma region UTILITY

void AddEnumNameAsComment(Json::Value &integerValue, const EnumNameMap &enumMap) {
    assert(integerValue.isIntegral());
    int64_t value = integerValue.as<Int64>();
    try {
        const std::string &str = enumMap.at(value);
        integerValue.setComment("//" + str, Json::CommentPlacement::commentAfterOnSameLine);
    } catch (const std::out_of_range &ex) {
        debug.error(CODE_LOCATION_TEXT_FORMAT);
    }
}
void AddEnumNamesAsComments(Json::Value &integerArrayValue, const EnumNameMap &enumMap) {
    assert(integerArrayValue.isArray());
    const Json::ArrayIndex size = integerArrayValue.size();
    for (Json::ArrayIndex i = 0; i < size; ++i) {
        AddEnumNameAsComment(integerArrayValue[i], enumMap);
    }
}
void AddEnumNamesToIndexAsComments(Json::Value &arrayValue, const EnumNameMap &enumMap) {
    assert(arrayValue.isArray());
    const Json::ArrayIndex size = arrayValue.size();
    for (Json::ArrayIndex i = 0; i < size; ++i) {
        try {
            const std::string &str = enumMap.at(i);
            arrayValue[i].setComment("//" + str, Json::commentBefore);
        } catch (const std::out_of_range &ex) {
            debug.error(CODE_LOCATION_TEXT_FORMAT);
        }
    }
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
        debug.info("[%s] path: '%s' - SUCCESS", __FUNCTION__, path);
        return true;
    } else
        debug.error("[%s] path: '%s' - FAIL", __FUNCTION__, path);

    return false;
}

// FromJson JSON from file
Json::Value FromFile(const char *path) {
    namespace fs = std::filesystem;
    const fs::path filePath = path;
    std::ifstream file(path, std::ios::in);
    if (!file.is_open()) {
        debug.error("[%s] path: '%s' - FAIL", __FUNCTION__, path);
        return Json::Value(Json::nullValue);
    }
    std::string fileData((std::istreambuf_iterator<char>(file)),
                         std::istreambuf_iterator<char>());
    file.close();

    Json::Value jsonObject;
    Json::Reader jsonReader;
    bool success = jsonReader.parse(fileData, jsonObject, true);
    if (!success) {
        debug.error("[%s] path: '%s' - %s", __FUNCTION__, path,
                    jsonReader.getFormattedErrorMessages().c_str());
        return Json::Value(Json::nullValue);
    }
    return jsonObject;
}
#pragma endregion
} // namespace Engine::JsonUtility
