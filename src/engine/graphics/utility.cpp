#include "utility.hpp"
#include <glad/gl.h>

namespace Engine {

void SetUniform(int location, int i) {
    glUniform1i(location, i);
}
void SetUniform(int location, const int *i, int count) {
    glUniform1iv(location, count, i);
}
void SetUniform(int location, const mat4 &m) {
    glUniformMatrix4fv(location, 1, false, (const float*)(&m));
}
void SetUniform(int location, const mat4 *m, int count) {
    glUniformMatrix4fv(location, count, false, (const float*)m);
}

} // namespace Engine