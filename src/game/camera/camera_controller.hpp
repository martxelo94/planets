#ifndef CAMERA_CONTROLLER_HPP
#define CAMERA_CONTROLLER_HPP

#include "engine/core/json_utility.hpp"
#include "engine/math/types.hpp"
#include "engine/graphics/camera_3d.hpp"

#define CAM_UP "cam.w"
#define CAM_DOWN "cam.s"
#define CAM_RIGHT "cam.d"
#define CAM_LEFT "cam.a"
#define CAM_ZOOM_IN "cam.zin"
#define CAM_ZOOM_OUT "cam.zout"
#define CAM_FAST_MODE "cam.fast"

using namespace Engine;

namespace Game
{
  class CameraController
  {
  public:
    enum Mode : uint8_t
    {
      orbit,
      Count
    };

  private:
    Camera3D &camera;
    Mode mode = Mode::orbit;

    // Orbit speed
    vec3 orbitAxisSpeed = {1,1,1};
    // Zoom
    float zoomSpeed = 1.0f;
    float minZoom = 1.0f, maxZoom = 100.0f;
    // Others
    float fastModeMultiplier = 2.0f;
    bool fastMode = false;

  public:
    CameraController(Camera3D &camera);
    void Update();
    static void SetDefaultKeybinds();

  private:
    void MoveOrbit();
    void Zoom();
    void FastMode();

  public:
    JSON_PARSE_DECL(CameraController)
  };
} // namespace TP

#endif