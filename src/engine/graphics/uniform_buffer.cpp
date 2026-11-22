#include "uniform_buffer.hpp"
#include <glad/gl.h>

namespace Engine{


UniformBuffer::~UniformBuffer() {
    assert(0 == _id);
}
void UniformBuffer::Init(size_t byteSize, GLenum usageHint) {
    assert(0 == _id);
    glGenBuffers(1, &_id);
    glBindBuffer(GL_UNIFORM_BUFFER, _id);
    glBufferData(GL_UNIFORM_BUFFER, byteSize, NULL, usageHint);
    _byteSize = byteSize;
}

void UniformBuffer::Free() {
    glDeleteBuffers(1, &_id);
    _id = 0;
    _byteSize = 0;
}

void UniformBuffer::Bind() const {
    glBindBuffer(GL_UNIFORM_BUFFER, _id);
}
void UniformBuffer::Bind(GLuint bindingPoint) const{
glBindBufferBase(GL_UNIFORM_BUFFER, bindingPoint, _id);
}
void UniformBuffer::Set(const void *ptrData, const size_t byteSize, const size_t offset) const {
    glBindBuffer(GL_UNIFORM_BUFFER, _id);
    
    assert(0 != _id);
    assert(offset < _byteSize);
    assert(offset + byteSize <= _byteSize);

    glBufferSubData(GL_UNIFORM_BUFFER, offset, byteSize, ptrData);
}

} // namespace Engine