#ifndef UNTILED_ASTRO_INSTANCE_HPP
#define UNTILED_ASTRO_INSTANCE_HPP

#include "astro_instance.hpp"
#include "engine/graphics/material.hpp"
#include "graphics/texture_buffer.hpp"

namespace Game {
class UntiledAstroInstance : public AstroInstance {
    Engine::Material material;
    Engine::TextureBuffer heightTexture;

public:
    using AstroInstance::AstroInstance;
    ~UntiledAstroInstance();
    void Generate() override;
    void Draw() const override;

    Engine::mat4 GetTransform() const;
    inline const Engine::Material &GetMaterial() const { return material; }
    inline const Engine::TextureBuffer &GetHeightTexture() const { return heightTexture; }
};
} // namespace Game

#endif