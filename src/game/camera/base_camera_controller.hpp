#ifndef BASE_CAMERA_CONTROLLER_HPP
#define BASE_CAMERA_CONTROLLER_HPP

#include "engine/core/json_utility.hpp"
#include "engine/math/types.hpp"

namespace Engine {
struct Camera3D;
}

namespace Game {
class BaseCameraController {
protected:
    Engine::Camera3D &camera;

    Engine::vec3 velocity = {};
    // speed
    float maxSpeed = 0;
    float drag = 0;
    Engine::vec3 axisSpeed = {1, 1, 1};
    // Zoom
    float zoomSpeed = 1.0f;
    float minZoom = 1.0f, maxZoom = 90.0f;
    // Others
    float fastModeMultiplier = 2.0f;
    bool fastMode = false;

public:
    BaseCameraController(Engine::Camera3D &camera);
    virtual ~BaseCameraController() = default;
    virtual void Update() = 0;

public:
    JSON_PARSE_DECL(BaseCameraController)
};
} // namespace Game

#endif