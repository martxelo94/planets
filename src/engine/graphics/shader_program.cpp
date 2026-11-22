#include "shader_program.hpp"
#include "core/debug.hpp"
#include "shader.hpp"
// #include <glad/gl.h>
#include <glad/gl.h>
#include <string>

namespace Engine {

namespace {

bool CheckGlProgramLinkErrors(GLuint id) {
    GLint status = GL_FALSE;
    glGetProgramiv(id, GL_LINK_STATUS, &status);
    if (status == GL_TRUE)
        return true;
    int infoLogLength = 0, maxLength = 0;
    glGetProgramiv(id, GL_INFO_LOG_LENGTH, &maxLength);
    std::string infoLog(maxLength, 0);
    glGetProgramInfoLog(id, maxLength, &infoLogLength, &infoLog[0]);

    debug.error("[%s] Program link error: \n%s", __FUNCTION__, infoLog.c_str());
    return false;
}
bool CheckGlProgramValidateErrors(GLuint id) {
    GLint status = GL_FALSE;
    glGetProgramiv(id, GL_VALIDATE_STATUS, &status);
    if (status == GL_TRUE)
        return true;
    int infoLogLength = 0, maxLength = 0;
    glGetProgramiv(id, GL_INFO_LOG_LENGTH, &maxLength);
    std::string infoLog(maxLength, 0);
    glGetProgramInfoLog(id, maxLength, &infoLogLength, &infoLog[0]);

    debug.error("[%s] Program validate error: \n%s", __FUNCTION__,
                infoLog.c_str());
    return false;
}
} // namespace

// ShaderProgram::ShaderProgram(ShaderProgram &&other)
//     : _id(std::exchange(other._id, 0)) {}
// ShaderProgram::~ShaderProgram() {
//     assert(_id == 0);
// }
bool ShaderProgram::Compile(const Shader *shaders, int shaderCount) {
    assert(_id == 0);
    _id = glCreateProgram();
    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
    bool result = true;
    for (int i = 0; i < shaderCount; ++i) {
        result &= AttachShader(shaders[i]);
    }

    glLinkProgram(_id);
    result &= CheckGlProgramLinkErrors(_id);

    if (!result) {
        glDeleteProgram(_id);
        _id = 0;
    }
    // int maxUniformComponents;
    // glGetIntegerv(GL_MAX_VERTEX_UNIFORM_COMPONENTS, &maxUniformComponents);
    // debug.info("SHADER GL_MAX_VERTEX_UNIFORM_COMPONENTS = %i", maxUniformComponents);
    // debug.info("SHADER max uniform mat4 array = %i", maxUniformComponents / 16);
    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
    return result;
}
bool ShaderProgram::Validate() const {
    glValidateProgram(_id);
    return CheckGlProgramValidateErrors(_id);
}

void ShaderProgram::Free() {
    assert(_id != 0);

    glDeleteProgram(_id);
    _id = 0;
    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}

int ShaderProgram::GetUniformLocation(const char *name) const {
    return glGetUniformLocation(_id, name);
}
int ShaderProgram::GetUniformBlockIndex(const char *name) const {
    return glGetUniformBlockIndex(_id, name);
}
void ShaderProgram::BindUniformBlock(const int uniformBlockIndex, const int uniformBlockBinding) const {
    glUniformBlockBinding(_id, uniformBlockIndex, uniformBlockBinding);
}
#if OPEN_GL_CONTEXT_VERSION_MAJOR >= 4
int ShaderProgram::GetSubroutineIndex(unsigned int shaderType, const char *name) const {
    return glGetSubroutineIndex(_id, shaderType, name);
}
int ShaderProgram::GetSubroutineUniformLocation(unsigned int shaderType, const char *name) const {
    return glGetSubroutineUniformLocation(_id, shaderType, name);
}
#endif
void ShaderProgram::Use() const {
    glUseProgram(_id);
    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}
void ShaderProgram::Unuse() { glUseProgram(0); }
bool ShaderProgram::AttachShader(const Shader &shader) {
    glAttachShader(_id, shader._id);
    unsigned int errors = debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
    return errors == 0;
}

} // namespace Engine