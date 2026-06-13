#include "planetas.h"

#include "engine/core/definitions.h"
#include "assets/asset_library.hpp"
#include "game/scenes/scene_manager.hpp"
#include <raylib.h>
#include <raymath.h>
#define RAYGUI_IMPLEMENTATION
#include "engine/graphics/raygui.h"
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
  TraceLog(LOG_NONE, PRINT_SEPARATOR_STR);

  planetas();

  // Application info
  const char *workingDir = GetWorkingDirectory();
  const char *appDir = GetApplicationDirectory();
  TraceLog(LOG_INFO, "[Working directory] %s", workingDir);
  TraceLog(LOG_INFO, "[Application directory] %s", appDir);

  // Window
  const int screenWidth = 800;
  const int screenHeight = 450;
  const char *screenTitle = "TilePlanets";
  InitWindow(screenWidth, screenHeight, screenTitle);
  SetWindowMinSize(10, 10);
  int currentMonitor = GetCurrentMonitor();
  SetWindowMaxSize(GetMonitorWidth(currentMonitor),
                   GetMonitorHeight(currentMonitor));

  SetWindowState(FLAG_WINDOW_RESIZABLE);

  SetTargetFPS(60); // Set our game to run at 60 frames-per-second

  //--------------------------------------------------------------------------------------
  TP::assets.Initialize();

  TP::SceneManager sceneManager;
  sceneManager.Initialize();

  TraceLog(LOG_NONE, PRINT_SEPARATOR_STR);
  // Main game loop
  while (!WindowShouldClose()) // Detect window close button or ESC key
  {
    // Update
    //----------------------------------------------------------------------------------
    sceneManager.Update();
    // Draw
    //----------------------------------------------------------------------------------
    BeginDrawing();
    ClearBackground(RAYWHITE);
    sceneManager.Draw();
    sceneManager.DrawGui(
        {GetScreenWidth() - 200.0f, 0, 200, (float)GetScreenHeight()});
    DrawFPS(10, 10);
    EndDrawing();
    //----------------------------------------------------------------------------------
  }
  TraceLog(LOG_NONE, PRINT_SEPARATOR_STR);

  // Planet planet;
  // bool loaded = planet.Load("resources/test_planet.json");
  // planet.name = loaded ? "Chiripiti" + planet.name : "Chiripitiflautico";
  // planet.Save("resources/test_planet.json");

  // De-Initialization
  //--------------------------------------------------------------------------------------
  sceneManager.Free();
  TP::assets.Free();
  CloseWindow(); // Close window and OpenGL context

  TraceLog(LOG_INFO, "Closing program");
  TraceLog(LOG_NONE, PRINT_SEPARATOR_STR);
  return 0;
}
