#ifndef IMGUI_UTILITY_HPP
#define IMGUI_UTILITY_HPP

#if DEBUG_MODE

#include "core/json_utility.hpp"

struct GLFWwindow;

namespace Engine {

struct Texture;
class LayerManager;
class Postprocessing;

namespace ImguiUtility {

void Init(GLFWwindow *window);
void Free();
void StartFrame();
void EndFrame();

void Image(const Texture &texture);
void Edit(const char *key, Json::Value &jsonObject);
template <typename T>
void Edit(const char *key, T &obj) {
    Json::Value jsonObject = JsonUtility::ToJson(obj);
    Edit(key, jsonObject);
    JsonUtility::FromJson(jsonObject, obj);
}
} // namespace ImguiUtility
} // namespace Engine

#define IMGUI_UTILITY_EDIT_DECL \
    void Edit()

#define IMGUI_UTILITY_EDIT_IMPL(TYPE) \
    void TYPE::Edit() {}

#define IMGUI_UTILITY_EDIT_JSON(KEY_STR)     \
    Json::Value jsonObject = ToJson();       \
    ImguiUtility::Edit(KEY_STR, jsonObject); \
    FromJson(jsonObject);

#endif // DEBUG_MODE
#endif