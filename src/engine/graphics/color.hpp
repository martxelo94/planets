#ifndef COLOR32_HPP
#define COLOR32_HPP

#include <glm/glm.hpp>
#include "engine/core/json_utility.hpp"

#define DEFAULT_COLOR 0xffffffff // white

namespace Engine {

struct Color32;
struct Color;

struct Color32 : public glm::vec<4, uint8_t> {
  Color32() = default;
  Color32(uint32_t hexCode);
  Color32(const Color &c);

  void SetUniformR(int location) const;
  void SetUniformRG(int location) const;
  void SetUniformRGB(int location) const;
  void SetUniformRGBA(int location) const;

  JSON_PARSE_DECL(Color32)
};

struct Color : public glm::vec<4, float> {
  Color() = default;
  Color(uint32_t hexCode);
  Color(const Color32 &c);

  void SetUniformR(int location) const;
  void SetUniformRG(int location) const;
  void SetUniformRGB(int location) const;
  void SetUniformRGBA(int location) const;

  JSON_PARSE_DECL(Color)
};
} // namespace Engine::Graphics

#endif