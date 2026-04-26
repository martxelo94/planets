#include "planetas.h"

#include <raylib.h>
#include <raymath.h>
#include "scenes/delaunay_test_scene.hpp"
#include "scenes/scene.hpp"
#include "definitions.h"
#include <string>
#include <vector>
#define RAYGUI_IMPLEMENTATION
#include "graphics/raygui.h"


int main()
{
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
  SetWindowMaxSize(GetMonitorWidth(currentMonitor), GetMonitorHeight(currentMonitor));

  SetWindowState(FLAG_WINDOW_RESIZABLE);

  SetTargetFPS(60); // Set our game to run at 60 frames-per-second

  //--------------------------------------------------------------------------------------
  TP::Scene *scene = nullptr;
  scene = new TP::DelaunayTestScene();
  scene->Initialize();

  TraceLog(LOG_NONE, PRINT_SEPARATOR_STR);
  // Main game loop
  while (!WindowShouldClose()) // Detect window close button or ESC key
  {
    // Update
    //----------------------------------------------------------------------------------
    scene->Update();
    // Draw
    //----------------------------------------------------------------------------------
    BeginDrawing();
    ClearBackground(RAYWHITE);
    scene->Draw();
    scene->DrawGui({GetScreenWidth() - 200.0f, 0, 200, (float)GetScreenHeight()});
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
  scene->Free();
  delete scene;

  CloseWindow(); // Close window and OpenGL context

  TraceLog(LOG_INFO, "Closing program");
  TraceLog(LOG_NONE, PRINT_SEPARATOR_STR);
  return 0;
}
