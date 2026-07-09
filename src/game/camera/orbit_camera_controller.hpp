#ifndef ORBIT_CAMERA_CONTROLLER_HPP
#define ORBIT_CAMERA_CONTROLLER_HPP

#include "base_camera_controller.hpp"

namespace Game
{
  class OrbitCameraController : public BaseCameraController
  {
  public:
    OrbitCameraController(Engine::Camera3D &camera);
    void Update() override;
    static void SetDefaultKeybinds();

  private:
    void MoveOrbit();
    void Zoom();
    void FastMode();
  };
} // namespace TP

#endif