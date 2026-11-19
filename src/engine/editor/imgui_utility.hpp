#ifndef EDITOR_IMGUI_UTILITY_HPP
#define EDITOR_IMGUI_UTILITY_HPP

#if DEBUG_MODE

#include "core/json_utility.hpp"

struct GLFWwindow;

namespace Editor {
namespace Gui {

void Init(GLFWwindow *window);
void Free();
void StartFrame();
void EndFrame();

bool Edit(const char *key, Json::Value &jsonObject);
template <typename T>
void Edit(const char *key, T &obj) {
    Json::Value jsonObject = Engine::JsonUtility::ToJson(obj);
    if (Edit(key, jsonObject))
        Engine::JsonUtility::FromJson(jsonObject, obj);
}
} // namespace Gui
} // namespace Editor

#define IMGUI_UTILITY_EDIT_DECL \
    void Edit()

#define IMGUI_UTILITY_EDIT_IMPL(TYPE) \
    void TYPE::Edit() {}

#define IMGUI_UTILITY_EDIT_JSON(KEY_STR)        \
    Json::Value jsonObject = ToJson();          \
    if (Editor::Gui::Edit(KEY_STR, jsonObject)) \
        FromJson(jsonObject);

#endif // DEBUG_MODE
#endif