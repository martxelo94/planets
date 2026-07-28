#include "utility.hpp"
// #include <glad/gl.h>

namespace Engine {

void SetUniform(int location, int i) {
    glUniform1i(location, i);
}
void SetUniform(int location, const int *i, int count) {
    glUniform1iv(location, count, i);
}
void SetUniform(int location, float f) {
    glUniform1f(location, f);
}
void SetUniform(int location, const float *f, int count) {
    glUniform1fv(location, count, f);
}
void SetUniform(int location, const vec2 &v) {
    glUniform2f(location, v.x, v.y);
}
void SetUniform(int location, const vec2 *v, int count) {
    glUniform2fv(location, count, (const float *)&v);
}

void SetUniform(int location, const vec3 &v) {
    glUniform3fv(location, 1, (const float *)(&v));
}
void SetUniform(int location, const vec3 *v, int count) {
    glUniform3fv(location, count, (const float *)v);
}
void SetUniform(int location, const mat4 &m) {
    glUniformMatrix4fv(location, 1, false, (const float *)(&m));
}
void SetUniform(int location, const mat4 *m, int count) {
    glUniformMatrix4fv(location, count, false, (const float *)m);
}
#if OPEN_GL_CONTEXT_VERSION_MAJOR >= 4
void SetUniformSubroutine(GLuint location, GLenum shaderType) {
    glUniformSubroutinesuiv(shaderType, 1, &location);
}
#endif

} // namespace Engine