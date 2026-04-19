#include "planetas.h"

#include <raylib.h>
#include <raymath.h>
#include "scenes/delaunay_test_scene.hpp"
#include "scenes/scene.hpp"
#include <string>
#include <vector>

int main() {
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

  SetTargetFPS(60); // Set our game to run at 60 frames-per-second

  //--------------------------------------------------------------------------------------
  TP::Scene *scene = nullptr;
  scene = new TP::DelaunayTestScene();
  // Main game loop
  while (!WindowShouldClose()) // Detect window close button or ESC key
  {
    // Update
    //----------------------------------------------------------------------------------
    scene->Update();
    // Draw
    //----------------------------------------------------------------------------------
    BeginDrawing();
    scene->Draw();
    scene->DrawGui();
    DrawFPS(10, 10);
    EndDrawing();
    //----------------------------------------------------------------------------------
  }

  Planet planet;
  bool loaded = planet.Load("resources/test_planet.json");
  planet.name = loaded ? "Chiripiti" + planet.name : "Chiripitiflautico";
  planet.Save("resources/test_planet.json");

  // De-Initialization
  //--------------------------------------------------------------------------------------
  scene->Free();
  delete scene;

  CloseWindow(); // Close window and OpenGL context

  return 0;
}
