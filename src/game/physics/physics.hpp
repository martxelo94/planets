#ifndef PHYSICS_HPP
#define PHYSICS_HPP

#include "engine/core/json_utility.hpp"
#include "engine/core/game_system.hpp"

namespace Game {
class Physics : public Engine::GameSystem {
public:
    float maxVelocity = 300.0f;
    float gravityConstant = 1.0f;
    double time = 0.0f;
    float timeScale = 1.0f;

    void Init() override final;
    void Free() override final;
    void Update() override final;
#if DEBUG_MODE
    void EditorGui() override final;
#endif

    float ComputeEscapeSpeedSq(float mass, float invRadius);
    float ComputeEscapeSpeed(float mass, float invRadius);

private:
    JSON_PARSE_DECL(Physics)
    JSON_FILE_IO_DECL(Physics)
};
extern Physics physics;
} // namespace Game

#endif