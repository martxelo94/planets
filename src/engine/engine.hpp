#ifndef ENGINE_HPP
#define ENGINE_HPP

namespace Engine {
void Init();
void Loop();
void Free();

void InitGLFW();
void FreeGLFW();

void SerializeFromFile(const char *jsonFolderPath);
void SerializeToFile(const char *jsonFolderPath);
} // namespace Engine

#endif