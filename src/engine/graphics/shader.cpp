#include "shader.hpp"
#include "core/debug.hpp"
// #include <glad/gl.h>

namespace Engine {

namespace {
std::string ReadShaderFile(const char *path) {
    std::ifstream file;
    file.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    try {
        file.open(path);
        std::string res((std::istreambuf_iterator<char>(file)),
                        std::istreambuf_iterator<char>());
        file.close();
        return res;
    } catch (std::ifstream::failure e) {
        debug.error("Exception opening/reading/closing file \"%s\"", path);
        return "";
    }
}
} // namespace

Shader::Shader(Shader &&other)
    : _id(std::exchange(other._id, 0))
    , _type(other._type) {}
Shader::~Shader() {
    assert(_id == 0);
}
bool Shader::Compile(const char *file, unsigned int type) {
    assert(_id == 0);

    _type = type;
    _id = glCreateShader(type);
    std::string source = ReadShaderFile(file);
    const char *cSource = source.c_str();
    glShaderSource(_id, 1, &cSource, NULL);
    glCompileShader(_id);

    // Check errors
    GLint status = GL_FALSE;
    glGetShaderiv(_id, GL_COMPILE_STATUS, &status);
    if (status == GL_TRUE)
        return true;
    int infoLogLength = 0, maxLength = 0;
    glGetShaderiv(_id, GL_INFO_LOG_LENGTH, &maxLength);
    std::string infoLog(maxLength, 0);
    glGetShaderInfoLog(_id, maxLength, &infoLogLength, &infoLog[0]);
    debug.error("Shader compile error: '%s'\n%s\n%s", file, infoLog.c_str(),
                cSource);
    return false;
}

void Shader::Free() {
    assert(_id != 0);

    glDeleteShader(_id);
    _id = 0;
    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}

} // namespace Engine