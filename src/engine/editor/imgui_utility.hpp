#ifndef IMGUI_UTILITY_HPP
#define IMGUI_UTILITY_HPP

#if DEBUG_MODE

struct GLFWwindow;
namespace Json {
struct Value;
}

namespace Engine {

struct Texture;
class LayerManager;
class Postprocessing;

class ImguiUtility {

public:
    static void Init(GLFWwindow *window);
    static void Free();
    static void StartFrame();
    static void EndFrame();

    static void Image(const Texture &texture);
    static void Edit(const char *key, Json::Value &jsonObject);
    template <typename T>
    static void Edit(const char *key, T &obj) {
        Json::Value jsonObject = JsonUtility::ToJson(obj);
        Edit(key, jsonObject);
        JsonUtility::FromJson(jsonObject, obj);
    }
    static void Edit(const char *key, LayerManager &);
};
} // namespace Engine

#define EDITOR_GUI_DECL \
    void EditorGui();

#define EDITOR_GUI_DECL_VIRTUAL \
    virtual void EditorGui() {}
#define EDITOR_GUI_DECL_OVERRIDE void EditorGui() override;

#define EDITOR_GUI_IMPL(TYPE, BODY_WITH_BRACKETS) \
    void TYPE::EditorGui() BODY_WITH_BRACKETS

#define EDITOR_GUI_COLLAPSING_HEADER(NAME)                                \
    static bool isCollapsingHeader##NAME##Open = true;                    \
    if (!ImGui::CollapsingHeader(#NAME, &isCollapsingHeader##NAME##Open)) \
        return;

#endif // DEBUG_MODE
#endif