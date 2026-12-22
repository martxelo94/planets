#include "engine/engine.hpp"
#include "engine/core/layer.hpp"
#include "engine/core/layer_manager.hpp"

#include "game/scenes/star_system_scene.hpp"
#include "game/scenes/delaunay_data_generation_scene.hpp"

#include "demo/primitive_render_demo.hpp"
#include "demo/shader_demo.hpp"
#include "demo/text_render_demo.hpp"

#include <CppUTest/TestHarness.h>
#include <CppUTest/UtestMacros.h>
#include <memory>

using namespace Engine;

TEST_GROUP(LayersTestGroup){};

IGNORE_TEST(LayersTestGroup, LayersInitFree) {
    // iniciar sistemas necesarios, basicamente todo el engine
    Engine::Init();
    // TODO: acordarse de añadir a mano todos los tipos de layer
    std::unique_ptr<Layer>
        layers[] = {
            std::make_unique<Game::StarSystemScene>(),
            std::make_unique<Game::DelaunayDataGenerationScene>(),
            std::make_unique<Demo::PrimitiveRenderDemo>(),
            std::make_unique<Demo::ShaderDemo>(),
            std::make_unique<Demo::TextRenderDemo>()};

    const size_t count = sizeof(layers) / sizeof(std::unique_ptr<Layer>);
    for (size_t i = 0; i < count; ++i) {
        layers[i]->Init();
        layers[i]->Free();
    }

    Engine::Free();
}
