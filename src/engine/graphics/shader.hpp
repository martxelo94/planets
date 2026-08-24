#ifndef SHADER_HPP
#define SHADER_HPP

namespace Engine {
struct Shader {
private:
  friend class ShaderProgram;

  unsigned int _id = 0;
  unsigned int _type = 0;

public:
  Shader() = default;
  Shader(Shader &&other);
  Shader(const Shader &) = delete;
  ~Shader();
  bool Compile(const char *file, unsigned int type);
  void Free();
};
} // namespace Engine

#endif