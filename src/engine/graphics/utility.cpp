#include "utility.hpp"
#include <glad/gl.h>

namespace Engine{

void SetUniform(int location, int i) {
    glUniform1i(location, i);
}
void SetUniform(int location, const mat4 &m) {
    glUniformMatrix4fv(location, 1, false, &(m[0][0]));
}

} // namespace Engine