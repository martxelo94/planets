#ifndef PHYSICS_HPP
#define PHYSICS_HPP

#include "engine/core/json_utility.hpp"
#include "engine/core/game_system.hpp"

namespace Game {
class Physics : public Engine::GameSystem {
public:
    float maxVelocity = 300.0f;
    float gravityConstant = 1.0f;

    void Init() override final;
    void Free() override final;

    float ComputeEscapeSpeedSq(float mass, float invRadius);
    float ComputeEscapeSpeed(float mass, float invRadius);

    JSON_FILE_IO_DECL(Physics)
};
extern Physics physics;
} // namespace Game

#endif