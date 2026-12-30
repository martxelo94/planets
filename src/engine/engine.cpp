// #include <glad/gl.h>
// #include <GLFW/glfw3.h>
#include <filesystem>

#include "engine.hpp"
#include "core/input/keyboard_device.hpp"
#include "core/input/mouse_device.hpp"
#include "core/input/keybinds.hpp"
#include "core/debug.hpp"
#include "core/file_system.hpp"
#include "core/time.hpp"
#include "core/window.hpp"
#include "core/layer_manager.hpp"
#include "core/game_system_manager.hpp"
#include "defines.hpp"
#include "graphics/primitive.hpp"
#include "graphics/text.hpp"
#include "graphics/postprocessing.hpp"
#if DEBUG_MODE
#include "editor/imgui_utility.hpp" // Only for DEBUG_MODE
#include <imgui.h>
#endif
namespace Engine {

namespace {

#if DEBUG_MODE
void EditorGui();
#endif
} // namespace

void Init() {
    // LOG SYSTEM
    // debug.Init();
    debug.log(Debug::ALL, PRINT_SEPARATOR_STR);

    InitGLFW();
    // Window
    window.Init();
    // Input
    keyboard.Init();
    mouse.Init();
    keybinds.Init();

    window.PollEvents(); // poll window events only

    debug.SetGlDebugCallback();
    {
        // Application info
        const std::string workingDir(std::filesystem::current_path().u8string());
        const std::string appDir = GetApplicationDirectory();
        const std::string resourcesDir = ResourcesPath();
        debug.log(Debug::INFO, "[Working directory] %s", workingDir.c_str());
        debug.log(Debug::INFO, "[Application directory] %s", appDir.c_str());
        debug.log(Debug::INFO, "[Resources directory] %s", resourcesDir.c_str());

        GLint value;
        glGetIntegerv(GL_MAX_GEOMETRY_OUTPUT_VERTICES, &value);
        debug.info("GL_MAX_GEOMETRY_OUTPUT_VERTICES: %d", value);
    }

    // ENGINE SYSTEMS
    time.Reset();
    time.SetTargetFrameRate(60);
// Graphics
#if DEBUG_MODE
    window.WindowHandleFunctionCall(Editor::Gui::Init);
#endif
    primitive.Init();
    text.Init();
    postprocessing.Init();
    // Game Scenes
    gameSystemManager.Init();
    layerManager.Init();
}

void Loop() {
    while (!window.ShouldClose()) // Detect window close button or ESC key
    {
        // debug.info("Engine:%s", __FUNCTION__);
        time.StartFrame();
        // Logic
        gameSystemManager.Update();
        layerManager.Update();
#if HOT_RELOAD
        if (keyboard.Mod(GLFW_MOD_CONTROL) && keyboard.Triggered(GLFW_KEY_R)) {
            Free(); // no queremos guardar
            Init();
            continue;
        }
#endif
// Draw
//----------------------------------------------------------------------------------
#if DEBUG_MODE
        {
            GLint drawFboId = 0, readFboId = 0;
            glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &drawFboId);
            glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &readFboId);
            // debug.info("Current Framebuffer {read: %d; draw: %d}", readFboId, drawFboId);
            assert(0 == drawFboId);
            assert(0 == readFboId);
        }
#endif
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
#if DEBUG_MODE
#endif
        postprocessing.StartFrameBuffer();
        layerManager.Draw();
        postprocessing.Draw();
        text.DrawFrame();
#if DEBUG_MODE
        Editor::Gui::StartFrame();
        EditorGui();
        Editor::Gui::EndFrame();
#endif

        window.SwapBuffers();
        // Input
        keyboard.Update();
        mouse.Update();
        window.PollEvents(); // poll events
        //----------------------------------------------------------------------------------
        time.EndFrame();
    }
}

void Free() {
    // Game Scenes
    layerManager.Free();
    gameSystemManager.Free();

    // ENGINE SYSTEMS
    postprocessing.Free();
    text.Free();
    primitive.Free();
#if DEBUG_MODE
    Editor::Gui::Free();
#endif
    keybinds.Free();
    keyboard.Free();
    mouse.Free();
    window.Free();

    FreeGLFW();

    debug.log(Debug::INFO, "Closing program");
    debug.log(Debug::ALL, PRINT_SEPARATOR_STR);
    // Engine::debug.Free();
}


void LoadFromFile(const char *resourcesPath){
    debug.FromFile(TextFormat("%sjson/singleton/debug.json", resourcesPath));
    window.FromFile(TextFormat("%sjson/singleton/window.json", resourcesPath));
    text.FromFile(TextFormat("%sjson/singleton/text.json", resourcesPath));
    postprocessing.FromFile(TextFormat("%sjson/singleton/postprocessing.json", resourcesPath));
    layerManager.FromFile(TextFormat("%sjson/singleton/layer_manager.json", resourcesPath));
}
void SaveToFile(const char* resourcesPath){
    debug.ToFile(TextFormat("%sjson/singleton/debug.json", resourcesPath));
    window.ToFile(TextFormat("%sjson/singleton/window.json", resourcesPath));
    text.ToFile(TextFormat("%sjson/singleton/text.json", resourcesPath));
    postprocessing.ToFile(TextFormat("%sjson/singleton/postprocessing.json", resourcesPath));
    layerManager.ToFile(TextFormat("%sjson/singleton/layer_manager.json", resourcesPath));
}

void InitGLFW() {
    // GLFW SYSTEM
    int waylandSupport = glfwPlatformSupported(GLFW_PLATFORM_WAYLAND);
    int x11Support = glfwPlatformSupported(GLFW_PLATFORM_X11);
    // glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_WAYLAND);
    int success = glfwInit();
    if (!success) {
        const char *description;
        int errorCode = glfwGetError(&description);
        debug.fatal("[%s] glfwInit failed with code '%x': %s", __FILE__, errorCode, description);
    }
}
void FreeGLFW() {
    glfwTerminate();
}

namespace {
#if DEBUG_MODE
void EditorGui() {

    static bool openDemo = true;
    ImGui::ShowDemoWindow(&openDemo);

    if (ImGui::Begin("Menu")) {
        if (ImGui::BeginTabBar("Tabs")) {

            if (ImGui::BeginTabItem("Game Systems Inspector")) {
                gameSystemManager.InspectorEditorGui();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Scene Inspector")) {
                layerManager.InpectorEditorGui();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Engine")) {

                if (ImGui::CollapsingHeader(VAR_NAME(LayerManager)))
                    layerManager.Edit();
                if (ImGui::CollapsingHeader(VAR_NAME(Debug)))
                    debug.Edit();
                if (ImGui::CollapsingHeader(VAR_NAME(Time)))
                    time.Edit();
                if (ImGui::CollapsingHeader(VAR_NAME(Window)))
                    window.Edit();
                if (ImGui::CollapsingHeader(VAR_NAME(Postprocessing)))
                    postprocessing.Edit();
                ImGui::EndTabItem();
            }
            ImGui::EndTabBar();
        }
        ImGui::End();
    }
}
#endif
} // namespace
} // namespace Engine