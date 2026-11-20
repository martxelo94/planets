#ifndef SHADER_HPP
#define SHADER_HPP

#include <set>

namespace Engine {
struct Shader {
private:
    friend class ShaderProgram;

    GLuint _id = 0;
    GLenum _type = 0;

public:
    Shader() = default;
    Shader(Shader &&other);
    Shader(const Shader &) = delete;
    ~Shader();
    bool Compile(const char *file, unsigned int type);
    void Free();

private:
    bool GetLinesFromFile(const std::string fileName, std::vector<std::string> &result, std::set<std::string> &filesIncludedAlready, bool isReadingIncludeFile = false) const;
};
} // namespace Engine

#endif