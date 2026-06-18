#include "shader.hpp"
#include "engine/core/log.hpp"
#include <glad/gl.h>

namespace Engine {

GLuint CompileShader(GLuint shaderType, const char *shaderFile);
GLuint AttachShader(GLuint shaderProgram, GLuint shaderType,
                    const char *shaderFile);
bool CheckGlProgramLinkErrors(GLuint id, const char **files, int fileCount);
std::string ReadShaderFile(const char *path);

Shader::Shader(Shader &&other) : _id(std::exchange(other._id, 0)) {}

bool Shader::CompileProgram(const char *vertFile, const char *fragFile) {
  _id = glCreateProgram();
  logger.PopGlErrors("[%s]: Failed creating shader program", __FUNCTION__);
  GLuint vertShader = AttachShader(_id, GL_VERTEX_SHADER, vertFile);
  GLuint fragShader = AttachShader(_id, GL_FRAGMENT_SHADER, fragFile);

  glLinkProgram(_id);
  const char *files[2] = {vertFile, fragFile};
  bool linkResult = CheckGlProgramLinkErrors(_id, files, 2);

  glDeleteShader(vertShader);
  glDeleteShader(fragShader);

  if (!linkResult)
    glDeleteProgram(_id);
  return linkResult;
}

void Shader::Free() {
  glDeleteProgram(_id);
  logger.PopGlErrors(__FUNCTION__);
}
int Shader::GetUniformLocation(const char *str) const {
  return glGetUniformLocation(_id, str);
}
GLuint CompileShader(GLuint shaderType, const char *shaderFile) {
  GLuint id = glCreateShader(shaderType);
  std::string source = ReadShaderFile(shaderFile);
  const char *cSource = source.c_str();
  glShaderSource(id, 1, &cSource, NULL);
  glCompileShader(id);

  // Check errors
  GLint status = GL_FALSE;
  glGetShaderiv(id, GL_COMPILE_STATUS, &status);
  if (status == GL_TRUE)
    return id;
  int infoLogLength = 0, maxLength = 0;
  glGetShaderiv(id, GL_INFO_LOG_LENGTH, &maxLength);
  std::string infoLog(maxLength, 0);
  glGetShaderInfoLog(id, maxLength, &infoLogLength, &infoLog[0]);
  logger(Log::ERROR, "Shader compile error: '%s'\n%s\n%s", shaderFile,
         infoLog.c_str(), cSource);
  return 0;
}
GLuint AttachShader(GLuint shaderProgram, GLuint shaderType,
                    const char *shaderFile) {
  GLuint shader = CompileShader(shaderType, shaderFile);
  glAttachShader(shaderProgram, shader);
  logger.PopGlErrors("[%s]: Failed creating %s shader", __FUNCTION__,
                     shaderType);
  return shader;
}
bool CheckGlProgramLinkErrors(GLuint id, const char **files, int fileCount) {
  GLint status = GL_FALSE;
  glGetProgramiv(id, GL_LINK_STATUS, &status);
  if (status == GL_TRUE)
    return true;
  int infoLogLength = 0, maxLength = 0;
  glGetProgramiv(id, GL_INFO_LOG_LENGTH, &maxLength);
  std::string infoLog(maxLength, 0);
  glGetProgramInfoLog(id, maxLength, &infoLogLength, &infoLog[0]);
  // pop error window
  std::ostringstream msg;
  msg << "ShaderProgram LINK ERROR" << std::endl;
  for (int i = 0; i < fileCount; ++i)
    msg << "\t" << files[i] << std::endl;
  msg << "Program link error: " << infoLog << std::endl;
  logger(Log::ERROR, msg.str().c_str());
  return false;
}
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
    logger(Log::ERROR, "Exception opening/reading/closing file \"%s\"", path);
    return "";
  }
}
} // namespace Engine