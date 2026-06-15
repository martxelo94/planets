#include "color.hpp"
#include <glad/gl.h>

namespace Engine::Graphics {
#pragma region COLOR32
Color32::Color32(uint32_t hexCode)
    : glm::vec<4, uint8_t>({uint8_t((hexCode & 0xFF000000) >> 24),
                            uint8_t((hexCode & 0x00FF0000) >> 16),
                            uint8_t((hexCode & 0x0000FF00) >> 8),
                            uint8_t(hexCode & 0x000000FF)}) {}

Color32::Color32(const Color &c) : glm::vec<4, uint8_t>(c * (float)0xFF) {}

void Color32::SetUniformR(int location) const {
  glUniform1f(location, (GLfloat)r);
}

void Color32::SetUniformRG(int location) const {
  glUniform2f(location, (GLfloat)r, (GLfloat)g);
}

void Color32::SetUniformRGB(int location) const {
  glUniform3f(location, (GLfloat)r, (GLfloat)g, (GLfloat)b);
}

void Color32::SetUniformRGBA(int location) const {
  glUniform4f(location, (GLfloat)r, (GLfloat)g, (GLfloat)b, (GLfloat)a);
}
#pragma endregion

#pragma region COLOR Floating

Color::Color(uint32_t hexCode)
    : glm::vec<4, float>(
          float((hexCode & 0xFF000000) >> 24) / float(0x000000FF),
          float((hexCode & 0x00FF0000) >> 16) / float(0x000000FF),
          float((hexCode & 0x0000FF00) >> 8) / float(0x000000FF),
          float(hexCode & 0x000000FF) / float(0x000000FF)) {}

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
#pragma endregion
} // namespace Engine::Graphics