#ifndef IMGUI_UTILITY_HPP
#define IMGUI_UTILITY_HPP

#if !NDEBUG

struct GLFWwindow;
namespace Json{
    struct Value;
}

namespace Engine::ImguiUtility {

void Init(GLFWwindow *window);
void Free();
void StartFrame();
void EndFrame();

void Edit(const char* key, Json::Value& jsonObject);

} // namespace Engine::ImguiUtility

#endif // !NDEBUG
#endif