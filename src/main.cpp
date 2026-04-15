#include "planetas.h"

#include <raylib.h>
#include <raymath.h>
#define RLIGHTS_IMPLEMENTATION
#include "rlights.h"

#include <string>
#include <vector>

int main() {
  planetas();

  std::vector<std::string> vec;
  vec.push_back("test_package");

  // Application info
  const char* workingDir = GetWorkingDirectory();
  const char* appDir = GetApplicationDirectory();
  TraceLog(LOG_INFO, "[Working directory] %s", workingDir);
  TraceLog(LOG_INFO, "[Application directory] %s", appDir);

  // Window
  const int screenWidth = 800;
  const int screenHeight = 450;
  const char *screenTitle = "TilePlanets";
  InitWindow(screenWidth, screenHeight, screenTitle);

  SetTargetFPS(60); // Set our game to run at 60 frames-per-second

  // Camera
  Camera3D camera = {};
  camera.position = {0.0f, 10.0f, 10.0f};
  camera.target = {0.0f, 0.0f, 0.0f};
  camera.up = {0.0f, 1.0f, 0.0f};
  camera.fovy = 45.0f;
  camera.projection = CAMERA_PERSPECTIVE;

  // Scene Objects
  Vector3 spherePosition = {0.0f, 0.0f, 0.0f};

  // Basic lighting
  Shader shader = LoadShader("resources/shaders/glsl330/lighting.vs",
                             "resources/shaders/glsl330/lighting.fs");
  shader.locs[SHADER_LOC_VECTOR_VIEW] = GetShaderLocation(shader, "viewPos");

  int ambientLoc = GetShaderLocation(shader, "ambient");
  SetShaderValue(shader, ambientLoc, (float[4]){0.1f, 0.1f, 0.1f, 0.1f},
                 SHADER_UNIFORM_VEC4);

  Light lights[MAX_LIGHTS];
  lights[0] = CreateLight(LIGHT_POINT, (Vector3){-2, 1, -2}, Vector3Zero(),
                          YELLOW, shader);
  lights[0].enabled = true;

  //--------------------------------------------------------------------------------------
  const float cameraRotationSpeed = DEG2RAD * 90; // 90 degrees per second
  // Main game loop
  while (!WindowShouldClose()) // Detect window close button or ESC key
  {
    // Update
    //----------------------------------------------------------------------------------
    // TODO: Update your variables here
    //----------------------------------------------------------------------------------
    const float deltaTime = GetFrameTime();
    int rotationDirection = 0;
    if (IsKeyDown(KEY_LEFT))
      rotationDirection = 1;
    if (IsKeyDown(KEY_RIGHT))
      rotationDirection = -1;
    camera.position = Vector3RotateByAxisAngle(
        camera.position, Vector3{0, 1, 0},
        rotationDirection * cameraRotationSpeed * deltaTime);
    // UpdateCamera(&camera, CAMERA_ORBITAL);
    SetShaderValue(shader, shader.locs[SHADER_LOC_VECTOR_VIEW],
                   &camera.position, SHADER_UNIFORM_VEC3);

    const float lightMoveSpeed = 10;
    Vector3 lightMoveDirection = Vector3Zero();
    if (IsKeyDown(KEY_W))
      lightMoveDirection.z += 1;
    if (IsKeyDown(KEY_S))
      lightMoveDirection.z -= 1;
    if (IsKeyDown(KEY_A))
      lightMoveDirection.x -= 1;
    if (IsKeyDown(KEY_D))
      lightMoveDirection.x += 1;
    lights[0].position += Vector3Scale(lightMoveDirection, lightMoveSpeed * deltaTime);
    for (int i = 0; i < MAX_LIGHTS; i++)
      UpdateLightValues(shader, lights[i]);
    // Draw
    //----------------------------------------------------------------------------------
    BeginDrawing();

    ClearBackground(RAYWHITE);

    BeginMode3D(camera);
    {

      BeginShaderMode(shader);
      {

        DrawSphere(spherePosition, 1.0f, GREEN);
        DrawSphereWires(spherePosition, 1.0f, 12, 12, BLACK);
      }
      EndShaderMode();

      DrawGrid(10, 1.0f);
      // Draw spheres to show where the lights are
      for (int i = 0; i < MAX_LIGHTS; i++) {
        if (lights[i].enabled)
          DrawSphereEx(lights[i].position, 0.2f, 8, 8, lights[i].color);
        else
          DrawSphereWires(lights[i].position, 0.2f, 8, 8,
                          ColorAlpha(lights[i].color, 0.3f));
      }
    }
    EndMode3D();

    // DrawText("Congrats! You created your first window!", 190, 200, 20,
    //          LIGHTGRAY);
    DrawFPS(10, 10);
    EndDrawing();
    //----------------------------------------------------------------------------------
  }

  Planet planet;
  bool loaded = planet.Load("resources/test_planet.json");
  planet.name = loaded? "Chiripiti" + planet.name : "Chiripitiflautico";
  planet.Save("resources/test_planet.json");

  // De-Initialization
  //--------------------------------------------------------------------------------------
  UnloadShader(shader);

  CloseWindow(); // Close window and OpenGL context

  planetas_print_vector(vec);

  return 0;
}
