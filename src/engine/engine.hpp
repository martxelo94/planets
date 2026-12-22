#ifndef ENGINE_HPP
#define ENGINE_HPP

namespace Engine {
void Init();
void Loop();
void Free();

void LoadFromFile(const char *resourcesPath);
void SaveToFile(const char* resourcesPath);

void InitGLFW();
void FreeGLFW();

} // namespace Engine

#endif