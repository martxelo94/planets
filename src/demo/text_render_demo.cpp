#include "text_render_demo.hpp"
#include "engine/core/scene_manager.hpp"
#include "engine/graphics/text.hpp"
#include "engine/graphics/color.hpp"

using namespace Engine;

namespace Demo {

ADD_SCENE(TextRenderDemo)

void TextRenderDemo::Init() {
    // TODO: implement me
}

void TextRenderDemo::Free() {
    // TODO: implement me
}

void TextRenderDemo::Update() {
    // TODO: implement me
}

void TextRenderDemo::Draw() {

    glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    text.Draw("Hello World", {}, 100, Color32::white);
}

} // namespace Demo