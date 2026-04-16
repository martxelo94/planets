#ifndef PHYSICS_HPP
#define PHYSICS_HPP

#include "../utility/json_utility.hpp"

namespace TP{
    class Physics{
        public:
        float maxVelocity = 300.0f;
        float gravityConstant = 1.0f;

        float ComputeEscapeSpeedSq(float mass, float invRadius); 

        JSON_PARSE_DECL(Physics)
    };
    extern Physics physics;
}

#endif