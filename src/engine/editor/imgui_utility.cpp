#include "imgui_utility.hpp"
#include <cstdint>
#include <imgui.h>
#if !NDEBUG
#include <imgui_impl_glfw.h>
// #define IMGUI_IMPL_OPENGL_LOADER_CUSTOM
#include <imgui_impl_opengl3.h>

#include "core/json_utility.hpp"

// #include <GLFW/glfw3.h>

namespace Engine::ImguiUtility {
void Init(GLFWwindow *window) {
    IMGUI_CHECKVERSION();
    ImGuiContext* context = ImGui::CreateContext();
    ImGui::SetCurrentContext(context);
    ImGuiIO& io = ImGui::GetIO();
    (void)io;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
}
void Free() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void StartFrame() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void EndFrame() {
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void Edit(const char* key, Json::Value& jsonObject){
    Json::ValueType type = jsonObject.type();
    switch(type){
        case Json::ValueType::intValue:
        {
            int v = jsonObject.asInt();
            ImGui::InputInt(key, &v);
            jsonObject = v;
        }
        break;
        case Json::ValueType::realValue:

        break;
        default:
        break;
    }
}
} // namespace Engine::ImguiUtility
#endif