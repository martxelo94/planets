#ifndef SHADER_PROGRAM_HPP
#define SHADER_PROGRAM_HPP

namespace Engine {
struct Shader;

struct ShaderProgram {
private:
  unsigned int _id = 0;

public:
  ShaderProgram() = default;
  ShaderProgram(ShaderProgram &&other);
  ShaderProgram(const ShaderProgram &) = delete;
  ~ShaderProgram();
  bool Compile(const Shader *shaders, int shaderCount);
  void Free();
  int GetUniformLocation(const char *name) const;
  void Use() const;
  static void Unuse();

private:
  bool AttachShader(const Shader &shader);
};
} // namespace Engine

#endif