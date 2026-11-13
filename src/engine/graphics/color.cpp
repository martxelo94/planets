#include "color.hpp"
// #include <glad/gl.h>
#include <json/config.h>
#include <json/value.h>
#include <limits>

namespace Engine {
#pragma region COLOR32
Color32::Color32(uint32_t hexCode)
    : Color32::vec(uint8_t((hexCode & 0xFF000000) >> 24),
                   uint8_t((hexCode & 0x00FF0000) >> 16),
                   uint8_t((hexCode & 0x0000FF00) >> 8),
                   uint8_t(hexCode & 0x000000FF)) {}

Color32::Color32(const Color &c)
    : Color32::vec(c * (float)std::numeric_limits<uint8_t>::max()) {}
Color32::Color32(const Color32::vec &v)
    : Color32::vec(v) {}
Color32::Color32(const vec4 &v)
    : Color32::vec(v.r * std::numeric_limits<uint8_t>::max(),
                   v.g * std::numeric_limits<uint8_t>::max(),
                   v.b * std::numeric_limits<uint8_t>::max(),
                   v.a * std::numeric_limits<uint8_t>::max()) {}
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
void Color32::SetClearColor() const {
    glClearColor((GLfloat)r / std::numeric_limits<uint8_t>::max(),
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
    jsonObject.setComment(Json::String("//COLOR32"), Json::commentAfterOnSameLine);
    return jsonObject;
}
void Color32::FromJson(const Json::Value &jsonObject) {
    r = jsonObject[0].as<Json::UInt>();
    g = jsonObject[1].as<Json::UInt>();
    b = jsonObject[2].as<Json::UInt>();
    a = jsonObject[3].as<Json::UInt>();
}

const Color32 Color32::white(Color32::vec{255, 255, 255, 255});
const Color32 Color32::black(Color32::vec{0, 0, 0, 255});
const Color32 Color32::grey(Color32::vec{100, 100, 100, 255});
const Color32 Color32::red(Color32::vec{255, 0, 0, 255});
const Color32 Color32::green(Color32::vec{0, 255, 0, 255});
const Color32 Color32::blue(Color32::vec{0, 0, 255, 255});
const Color32 Color32::yellow(Color32::vec{255, 255, 0, 255});

#pragma endregion

#pragma region COLOR Floating

Color::Color(uint32_t hexCode)
    : Color::vec(
          float((hexCode & 0xFF000000) >> 24) / float(0x000000FF),
          float((hexCode & 0x00FF0000) >> 16) / float(0x000000FF),
          float((hexCode & 0x0000FF00) >> 8) / float(0x000000FF),
          float(hexCode & 0x000000FF) / float(0x000000FF)) {}
Color::Color(const Color32 &c)
    : Color::vec(float(c.r) / std::numeric_limits<uint8_t>::max(),
                 float(c.g) / std::numeric_limits<uint8_t>::max(),
                 float(c.b) / std::numeric_limits<uint8_t>::max(),
                 float(c.a) / std::numeric_limits<uint8_t>::max()) {}
Color::Color(const Color::vec &v)
    : Color::vec(v) {}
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
void Color::SetClearColor() const {
    glClearColor(r, g, b, a);
}
Json::Value Color::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::arrayValue);
    jsonObject.append(Json::Value(r));
    jsonObject.append(Json::Value(g));
    jsonObject.append(Json::Value(b));
    jsonObject.append(Json::Value(a));
    jsonObject.setComment(Json::String("//COLOR"), Json::commentAfterOnSameLine);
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