#include <filesystem>
#include <glad/gl.h>

#include "engine.hpp"
#include "engine/core/input/keyboard_device.hpp"
#include "engine/core/input/mouse_device.hpp"
#include "engine/core/input/keybinds.hpp"
#include "engine/core/debug.hpp"
#include "engine/core/time.hpp"
#include "engine/core/window.hpp"
#include "engine/defines.hpp"
#include "engine/graphics/primitive.hpp"
#include "engine/core/scene_manager.hpp"

namespace Engine {

namespace {

void InitImGui();
void UpdateImGui();
void FreeImGui();

void glfwErrorCallback(int code, const char *description) {
    debug.error("[ERROR:%i] %s", code, description);
}
} // namespace

void Init() {
    // LOG SYSTEM
    // debug.Init();
    debug.log(Debug::ALL, PRINT_SEPARATOR_STR);
    {
        // GLFW SYSTEM
        int platformSupported = glfwPlatformSupported(GLFW_PLATFORM_WAYLAND);
        glfwSetErrorCallback(glfwErrorCallback);
        int errorCode = glfwInit();
        // debug.PopGlErrors(__FUNCTION__);
        if (errorCode) {
            const char *description;
            errorCode = glfwGetError(&description);
            debug.fatal("[%s] glfwInit failed with code '%x': %s", __FILE__, errorCode, description);
        }
    }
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
    // Window
    window.Init();
    // Input
    keyboard.Init();
    mouse.Init();
    keybinds.Init();
    // Graphics
    primitive.Init();
    // Scenes
    sceneManager.Init();

    {
        // GLAD SYSTEM
        int errorCode = gladLoadGL(glfwGetProcAddress);
        if (!errorCode) {
            debug.fatal("gladLoadGLLoader failed with code '%i'", errorCode);
        }
        errorCode = gladLoaderLoadGL();
        if (!errorCode) {
            debug.fatal("gladLoadGL failed with code '%i'", errorCode);
        }
        glfwSwapInterval(1);
    }
}

void Loop() {
    while (!window.ShouldClose()) // Detect window close button or ESC key
    {
        time.StartFrame();
        // Input
        keyboard.Update();
        mouse.Update();
        glfwPollEvents();
        // Logic
        sceneManager.Update();
        // Draw
        //----------------------------------------------------------------------------------
        sceneManager.Draw();
        sceneManager.DrawGui();

        window.SwapBuffers();
        //----------------------------------------------------------------------------------
        time.EndFrame();
    }
}

void Free() {

    sceneManager.Free();

    // ENGINE SYSTEMS
    primitive.Free();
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