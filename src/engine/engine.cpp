#include <filesystem>
#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include "engine.hpp"
#include "engine/core/input/keyboard_device.hpp"
#include "engine/core/input/mouse_device.hpp"
#include "engine/core/input/keybinds.hpp"
#include "engine/core/debug.hpp"
#include "engine/core/time.hpp"
#include "engine/core/window.hpp"
#include "engine/core/scene_manager.hpp"
#include "engine/core/game_system_manager.hpp"
#include "engine/defines.hpp"
#include "engine/graphics/primitive.hpp"
#include "engine/graphics/text.hpp"
#include "engine/graphics/postprocessing.hpp"

namespace Engine {

namespace {

void InitImGui();
void UpdateImGui();
void FreeImGui();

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
    {
        // GLAD SYSTEM
        int errorCode = gladLoadGL(glfwGetProcAddress);
        if (!errorCode) {
            debug.fatal("gladLoadGLLoader failed with code '%i'", errorCode);
        }
        // errorCode = gladLoaderLoadGL();
        // if (!errorCode) {
        //     debug.fatal("gladLoadGL failed with code '%i'", errorCode);
        // }
        // glfwSwapInterval(1);

        // openGL alpha blending
        // glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        // glEnable(GL_BLEND); // Does not work with G-BUFFER!!!
        // glEnable(GL_DEPTH_TEST);
        // glEnable(GL_CULL_FACE);
    }
    glfwPollEvents(); // poll window events only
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
        sceneManager.Draw();

        window.SwapBuffers();
        // Input
        keyboard.Update();
        mouse.Update();
        glfwPollEvents();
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