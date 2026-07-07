#ifndef TEXT_RENDER_DEMO_HPP
#define TEXT_RENDER_DEMO_HPP

#include "engine/core/scene.hpp"

namespace Demo {

class TextRenderDemo : public Engine::Scene {

public:
    void Init() override;
    void Free() override;
    void Update() override;
    void Draw() override;
};

} // namespace Demo

#endif