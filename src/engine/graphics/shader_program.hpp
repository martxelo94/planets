#ifndef SHADER_PROGRAM_HPP
#define SHADER_PROGRAM_HPP

namespace Engine {
struct Shader;

struct ShaderProgram {
private:
    unsigned int _id = 0;

public:
    // ShaderProgram() = default;
    // ShaderProgram(ShaderProgram &&other);
    // ShaderProgram(const ShaderProgram &) = delete;
    // ShaderProgram(const ShaderProgram &) = default;
    // ~ShaderProgram();
    bool Compile(const Shader *shaders, int shaderCount);
    bool Validate() const;
    void Free();
    inline bool IsValid() const { return _id != 0; }

    int GetUniformLocation(const char *name) const;
    int GetUniformBlockIndex(const char* name) const;
    void BindUniformBlock(const int uniformBlockIndex, const int uniformBlockBinding) const;
#if OPEN_GL_CONTEXT_VERSION_MAJOR >= 4
    int GetSubroutineIndex(unsigned int shaderType, const char *name) const;
    int GetSubroutineUniformLocation(unsigned int shaderType, const char *name) const;
#endif
    void Use() const;
    static void Unuse();

private:
    bool AttachShader(const Shader &shader);
};
} // namespace Engine

#endif