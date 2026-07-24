// #include <glad/gl.h>
// #include <GLFW/glfw3.h>
#include <filesystem>

#include "engine.hpp"
#include "core/input/keyboard_device.hpp"
#include "core/input/mouse_device.hpp"
#include "core/input/keybinds.hpp"
#include "core/debug.hpp"
#include "core/time.hpp"
#include "core/window.hpp"
#include "core/scene_manager.hpp"
#include "core/game_system_manager.hpp"
#include "defines.hpp"
#include "graphics/primitive.hpp"
#include "graphics/text.hpp"
#include "graphics/postprocessing.hpp"
#include "editor/imgui_utility.hpp" // Only for DEBUG_MODE

namespace Engine {

namespace {
void glfwErrorCallback(int code, const char *description) {
    debug.error("[ERROR:%i] %s", code, description);
}
void glad_errorCallback(void *ret, const char *name, GLADapiproc apiproc, int len_args, ...) {
}
} // namespace

void Init() {
    // LOG SYSTEM
    // debug.Init();
    debug.log(Debug::ALL, PRINT_SEPARATOR_STR);
    {
        // GLFW SYSTEM
        int waylandSupport = glfwPlatformSupported(GLFW_PLATFORM_WAYLAND);
        int x11Support = glfwPlatformSupported(GLFW_PLATFORM_X11);
        glfwSetErrorCallback(glfwErrorCallback);
        // glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_WAYLAND);
        int success = glfwInit();
        // debug.PopGlErrors(__FUNCTION__);
        if (!success) {
            // assert(false);
            const char *description;
            int errorCode = glfwGetError(&description);
            debug.fatal("[%s] glfwInit failed with code '%x': %s", __FILE__, errorCode, description);
        }
    }
    // Window
    window.Init();

    window.PollEvents(); // poll window events only
    {
        // Application info
        const std::string workingDir = std::filesystem::current_path();
        const std::string appDir = GetApplicationDirectory();
        debug.log(Debug::INFO, "[Working directory] %s",
                  workingDir.c_str());
        debug.log(Debug::INFO, "[Application directory] %s",
                  appDir.c_str());
    }

    // ENGINE SYSTEMS
    time.Reset();
    time.SetTargetFrameRate(60);
    // Input
    keyboard.Init();
    mouse.Init();
    keybinds.Init();
// Graphics
#if DEBUG_MODE
    window.WindowHandleFunctionCall(ImguiUtility::Init);
#endif
    primitive.Init();
    text.Init();
    postprocessing.Init();
    // Game Scenes
    gameSystemManager.Init();
    sceneManager.Init();
}

void Loop() {
    while (!window.ShouldClose()) // Detect window close button or ESC key
    {
        // debug.info("Engine:%s", __FUNCTION__);
        time.StartFrame();
        // Logic
        gameSystemManager.Update();
        sceneManager.Update();
// Draw
//----------------------------------------------------------------------------------
#if DEBUG_MODE
        ImguiUtility::StartFrame();
#endif
        sceneManager.Draw();

#if DEBUG_MODE
        sceneManager.EditorGui();
        ImguiUtility::EndFrame();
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
    sceneManager.Free();
    gameSystemManager.Free();

    // ENGINE SYSTEMS
    postprocessing.Free();
    text.Free();
    primitive.Free();
#if DEBUG_MODE
    ImguiUtility::Free();
#endif
    keybinds.Free();
    keyboard.Free();
    mouse.Free();
    window.Free();

    glfwTerminate();

    debug.log(Debug::INFO, "Closing program");
    debug.log(Debug::ALL, PRINT_SEPARATOR_STR);
    // Engine::debug.Free();
}

namespace {

}
} // namespace Engine