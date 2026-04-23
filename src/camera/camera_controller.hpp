#ifndef CAMERA_CONTROLLER_HPP
#define CAMERA_CONTROLLER_HPP

#include <raylib.h>
#include "../utility/json_utility.hpp"

namespace TP {
class CameraController {
private:
  Camera3D &camera;

  // Orbit speed
  Vector3 orbitAxisSpeed;
  //Zoom
  float zoomSpeed;
  float minZoom, maxZoom;
  // Others
  float fastModeMultiplier;
public:
  CameraController(Camera &camera);
  void Update();

  JSON_PARSE_DECL(CameraController)
};
} // namespace TP

#endif