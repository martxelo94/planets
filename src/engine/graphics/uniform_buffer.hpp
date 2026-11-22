#ifndef UNIFORM_BUFFER_HPP
#define UNIFORM_BUFFER_HPP

namespace Engine{
    
    struct UniformBuffer{
        private:
        GLuint _id = 0;
        size_t _byteSize = 0;

        public:
        UniformBuffer() = default;
        ~UniformBuffer();
        void Init(size_t byteSize, GLenum usageHint = GL_STREAM_DRAW);
        void Free();
        void Bind() const;
        void Bind(GLuint bindingPoint) const;
        void Set(const void* ptrData, const size_t byteSize, const size_t offset) const;
    };
}

#endif
