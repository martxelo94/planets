#include "utility.hpp"

#include "core/window.hpp"
#include "graphics/primitive.hpp"
#include "graphics/text.hpp"

using namespace Engine;

namespace Editor {
void DrawEditorSceneElements(const Engine::vec3 &cameraPos, const Engine::mat4 &view, const char *sceneName) {
    primitive.DrawGrid(cameraPos, 1, 1000, Color32::white, Color32::grey);
    const vec2 axisSize{50, 5};
    primitive.DrawWorldAxis(view, vec2{axisSize.x}, axisSize.x, axisSize.y);

    text.DrawFPS({0, window.GetHeight() - 20}, 10);
    text.Draw(sceneName, {0, window.GetHeight() - 10}, 10.0f, Color32::white);
}
} // namespace Editor