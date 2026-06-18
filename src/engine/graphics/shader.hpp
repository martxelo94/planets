#ifndef SHADER_HPP
#define SHADER_HPP

namespace Engine{
    struct Shader{
        private:
        unsigned int _id = 0;
        public:
        Shader() = default;
        Shader(Shader&& other);
        Shader(const Shader&) = delete;
        bool CompileProgram(const char* vertFile, const char* fragFile);
        void Free();
        int GetUniformLocation(const char* str) const;
    };
}

#endif