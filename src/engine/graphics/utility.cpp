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
    glUniformMatrix4fv(location, 1, false, &(m[0][0]));
}
void SetUniform(int location, const mat4 *m, int count) {
    glUniformMatrix4fv(location, count, false, &((*m)[0][0]));
}

} // namespace Engine