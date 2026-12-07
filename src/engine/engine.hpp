#ifndef ENGINE_HPP
#define ENGINE_HPP

namespace Engine {
void Init();
void Loop();
void Free();

void InitGLFW();
void FreeGLFW();
} // namespace Engine

#endif