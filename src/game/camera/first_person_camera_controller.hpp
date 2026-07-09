#ifndef FIRST_PERSON_CAMERA_CONTROLLER_HPP
#define FIRST_PERSON_CAMERA_CONTROLLER_HPP

#include "base_camera_controller.hpp"

namespace Game {
class FirstPersonCameraController : public BaseCameraController {
public:
    FirstPersonCameraController(Engine::Camera3D &camera);
    void Update() override;
    static void SetDefaultKeybinds();

private:
    void Move();
    void Zoom();
    void FastMode();
    void LookAt();
};
} // namespace Game

#endif