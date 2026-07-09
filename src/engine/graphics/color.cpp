#include "color.hpp"
#include "engine/core/debug.hpp"
#include <glad/gl.h>

namespace Engine {
#pragma region COLOR32
Color32::Color32(uint32_t hexCode)
    : glm::vec<4, uint8_t>({uint8_t((hexCode & 0xFF000000) >> 24),
                            uint8_t((hexCode & 0x00FF0000) >> 16),
                            uint8_t((hexCode & 0x0000FF00) >> 8),
                            uint8_t(hexCode & 0x000000FF)}) {}

Color32::Color32(const Color &c)
    : glm::vec<4, uint8_t>(c * (float)std::numeric_limits<uint8_t>::max()) {}
Color32::Color32(const glm::vec<4, uint8_t> &v)
    : glm::vec<4, uint8_t>(v) {}

void Color32::SetUniformR(int location) const {
    glUniform1f(location,
                (GLfloat)r / std::numeric_limits<uint8_t>::max());
}

void Color32::SetUniformRG(int location) const {
    glUniform2f(location,
                (GLfloat)r / std::numeric_limits<uint8_t>::max(),
                (GLfloat)g / std::numeric_limits<uint8_t>::max());
}

void Color32::SetUniformRGB(int location) const {
    glUniform3f(location,
                (GLfloat)r / std::numeric_limits<uint8_t>::max(),
                (GLfloat)g / std::numeric_limits<uint8_t>::max(),
                (GLfloat)b / std::numeric_limits<uint8_t>::max());
}

void Color32::SetUniformRGBA(int location) const {
    glUniform4f(location,
                (GLfloat)r / std::numeric_limits<uint8_t>::max(),
                (GLfloat)g / std::numeric_limits<uint8_t>::max(),
                (GLfloat)b / std::numeric_limits<uint8_t>::max(),
                (GLfloat)a / std::numeric_limits<uint8_t>::max());
}

Json::Value Color32::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::arrayValue);
    jsonObject.append(Json::Value((uint32_t)r));
    jsonObject.append(Json::Value((uint32_t)g));
    jsonObject.append(Json::Value((uint32_t)b));
    jsonObject.append(Json::Value((uint32_t)a));
    return jsonObject;
}
void Color32::FromJson(const Json::Value &jsonObject) {
    r = jsonObject[0].as<Json::UInt>();
    g = jsonObject[1].as<Json::UInt>();
    b = jsonObject[2].as<Json::UInt>();
    a = jsonObject[3].as<Json::UInt>();
}

const Color32 Color32::white({255, 255, 255, 255});
const Color32 Color32::black({0, 0, 0, 255});
const Color32 Color32::grey({100, 100, 100, 255});
const Color32 Color32::red({255, 0, 0, 255});
const Color32 Color32::green({0, 255, 0, 255});
const Color32 Color32::blue({0, 0, 255, 255});
const Color32 Color32::yellow({255, 255, 0, 255});

#pragma endregion

#pragma region COLOR Floating

Color::Color(uint32_t hexCode)
    : glm::vec<4, float>(
          float((hexCode & 0xFF000000) >> 24) / float(0x000000FF),
          float((hexCode & 0x00FF0000) >> 16) / float(0x000000FF),
          float((hexCode & 0x0000FF00) >> 8) / float(0x000000FF),
          float(hexCode & 0x000000FF) / float(0x000000FF)) {}
Color::Color(const Color32 &c)
    : glm::vec<4, float>(float(c.r) / std::numeric_limits<uint8_t>::max(),
                         float(c.g) / std::numeric_limits<uint8_t>::max(),
                         float(c.b) / std::numeric_limits<uint8_t>::max(),
                         float(c.a) / std::numeric_limits<uint8_t>::max()) {}
Color::Color(const vec4 &v)
    : glm::vec<4, float>(v) {}
void Color::SetUniformR(int location) const {
    glUniform1f(location, (GLfloat)r);
}

void Color::SetUniformRG(int location) const {
    glUniform2f(location, (GLfloat)r, (GLfloat)g);
}

void Color::SetUniformRGB(int location) const {
    glUniform3f(location, (GLfloat)r, (GLfloat)g, (GLfloat)b);
}

void Color::SetUniformRGBA(int location) const {
    glUniform4f(location, (GLfloat)r, (GLfloat)g, (GLfloat)b, (GLfloat)a);
}
Json::Value Color::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::arrayValue);
    jsonObject.append(Json::Value(r));
    jsonObject.append(Json::Value(g));
    jsonObject.append(Json::Value(b));
    jsonObject.append(Json::Value(a));
    return jsonObject;
}
void Color::FromJson(const Json::Value &jsonObject) {
    r = jsonObject[0].as<float>();
    g = jsonObject[1].as<float>();
    b = jsonObject[2].as<float>();
    a = jsonObject[3].as<float>();
}
#pragma endregion
} // namespace Engine