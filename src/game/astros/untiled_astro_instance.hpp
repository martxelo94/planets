#ifndef UNTILED_ASTRO_INSTANCE_HPP
#define UNTILED_ASTRO_INSTANCE_HPP

#include "astro_instance.hpp"
#include "engine/graphics/material.hpp"
#include "graphics/texture_buffer.hpp"

namespace Game {
class UntiledAstroInstance : public AstroInstance {
    Engine::Material material;
    public:
    Engine::TextureBuffer heightTexture;
    using AstroInstance::AstroInstance;
    void Generate() override;
    void Draw() const override;

    Engine::mat4 GetTransform() const;
    inline const Engine::Material &GetMaterial() const { return material; }
};
} // namespace Game

#endif