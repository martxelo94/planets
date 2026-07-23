#ifndef COLOR32_HPP
#define COLOR32_HPP

#include <glm/glm.hpp>
#include "core/json_utility.hpp"

#define DEFAULT_COLOR 0xffffffff // white

namespace Engine {

struct Color32;
struct Color;

struct Color32 : public glm::vec<4, uint8_t> {
  typedef glm::vec<4, uint8_t> vec;
  Color32() = default;
  Color32(uint32_t hexCode);
  Color32(const Color &c);
  Color32(const vec& v);
  Color32(const glm::vec4& v);

  void SetUniformR(int location) const;
  void SetUniformRG(int location) const;
  void SetUniformRGB(int location) const;
  void SetUniformRGBA(int location) const;

  void SetClearColor() const;

  JSON_PARSE_DECL(Color32)

  static const Color32 white;
  static const Color32 black;
  static const Color32 grey;
  static const Color32 red;
  static const Color32 green;
  static const Color32 blue;
  static const Color32 yellow;
};

struct Color : public glm::vec4 {
  typedef glm::vec4 vec;
  Color() = default;
  Color(const vec& v);
  Color(uint32_t hexCode);
  Color(const Color32 &c);

  void SetUniformR(int location) const;
  void SetUniformRG(int location) const;
  void SetUniformRGB(int location) const;
  void SetUniformRGBA(int location) const;

  void SetClearColor() const;

  JSON_PARSE_DECL(Color)
};
} // namespace Engine::Graphics

#endif