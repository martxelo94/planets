#ifndef TEXT_RENDER_DEMO_HPP
#define TEXT_RENDER_DEMO_HPP

#include "engine/core/layer.hpp"

namespace Demo {

class TextRenderDemo : public Engine::Layer {

public:
    void Init() override;
    void Free() override;
    void Update() override;
    void Draw() override;
};

} // namespace Demo

#endif