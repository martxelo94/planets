#include "planetas.h"

#include "engine/core/input/keyboard_device.hpp"
#include "engine/core/input/mouse_device.hpp"
#include "engine/core/log.hpp"
#include "engine/core/time.hpp"
#include "engine/core/window.hpp"
#include "engine/defines.hpp"
#include "game/scenes/scene_manager.hpp"
#include <filesystem>
#if !NDEBUG
#include <CppUTest/CommandLineTestRunner.h>
#endif

int main(int ac, char **av) {
#if !NDEBUG
  {
    int result = CommandLineTestRunner::RunAllTests(ac, av);
    if (result != 0)
      return result;
  }
#endif
  Engine::logger(Engine::Log::NONE, PRINT_SEPARATOR_STR);

  planetas();

  // Application info
  const std::string workingDir = std::filesystem::current_path();
  const std::string appDir = Engine::GetApplicationDirectory();
  Engine::logger(Engine::Log::INFO, "[Working directory] %s",
                 workingDir.c_str());
  Engine::logger(Engine::Log::INFO, "[Application directory] %s",
                 appDir.c_str());

  // Window
  const int screenWidth = 800;
  const int screenHeight = 450;
  const char *screenTitle = "TilePlanets";
  Engine::window.Initialize({screenWidth, screenHeight}, screenTitle);

  Engine::time.Reset();
  Engine::time.SetTargetFrameRate(60);

  // Input
  Engine::keyboard.Initialize();
  Engine::mouse.Initialize();
  //--------------------------------------------------------------------------------------

  Game::SceneManager sceneManager;
  sceneManager.Initialize();

  Engine::logger(Engine::Log::NONE, PRINT_SEPARATOR_STR);
  // Main game loop
  while (!Engine::window.ShouldClose()) // Detect window close button or ESC key
  {
    Engine::time.StartFrame();
    // Update
    //----------------------------------------------------------------------------------
    sceneManager.Update();
    // Draw
    //----------------------------------------------------------------------------------
    sceneManager.Draw();
    sceneManager.DrawGui();
    //----------------------------------------------------------------------------------
    Engine::time.EndFrame();
  }
  Engine::logger(Engine::Log::NONE, PRINT_SEPARATOR_STR);

  // Planet planet;
  // bool loaded = planet.Load("resources/test_planet.json");
  // planet.name = loaded ? "Chiripiti" + planet.name : "Chiripitiflautico";
  // planet.Save("resources/test_planet.json");

  // De-Initialization
  //--------------------------------------------------------------------------------------
  // Input
  Engine::keyboard.Free();
  Engine::mouse.Free();
  sceneManager.Free();
  Engine::window.Free();

  Engine::logger(Engine::Log::INFO, "Closing program");
  Engine::logger(Engine::Log::NONE, PRINT_SEPARATOR_STR);
  return 0;
}
