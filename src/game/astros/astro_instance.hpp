#ifndef ASTRO_INSTANCE_HPP
#define ASTRO_INSTANCE_HPP

#include "astro_data.hpp"
#include "engine/math/types.hpp"

namespace Game {

class AstroInstance {
protected:
    Engine::mat4 modelTransform;

public:
    Engine::vec3 position = {0, 0, 0}; // world position
    Engine::vec3 upAxis = {0, 1, 0};
    float rotation = 0.0f; // current angle rotation in radians
    const AstroData &data;

public:
    AstroInstance(const AstroData &data);
    virtual ~AstroInstance() {}
    const Engine::mat4 &GetModelTransform() const;
    void ComputeModelTransform();

public:
    virtual void Generate() = 0;
    virtual void Draw() const = 0;
};
} // namespace Game

#endif