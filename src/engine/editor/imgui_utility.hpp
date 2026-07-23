#ifndef IMGUI_UTILITY_HPP
#define IMGUI_UTILITY_HPP

#if !NDEBUG
#include <imgui.h>

struct GLFWwindow;

namespace Engine::ImguiUtility {

void Init(GLFWwindow *window);
void Free();
void StartFrame();
void EndFrame();

} // namespace Engine::ImguiUtility

#endif // !NDEBUG
#endif