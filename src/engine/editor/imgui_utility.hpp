#ifndef IMGUI_UTILITY_HPP
#define IMGUI_UTILITY_HPP

#if DEBUG_MODE

struct GLFWwindow;
namespace Json {
struct Value;
}

namespace Engine {

struct Texture;

namespace ImguiUtility {

void Init(GLFWwindow *window);
void Free();
void StartFrame();
void EndFrame();

void Edit(const char *key, Json::Value &jsonObject);
void Image(const Texture &texture);
} // namespace ImguiUtility
} // namespace Engine

#define EDITOR_GUI_DECL void EditorGui();
#define EDITOR_GUI_DECL_VIRTUAL \
    virtual void EditorGui() {}
#define EDITOR_GUI_DECL_OVERRIDE void EditorGui() override;

#define EDITOR_GUI_IMPL(TYPE, BODY_WITH_BRACKETS) \
    void TYPE::EditorGui() BODY_WITH_BRACKETS

#define EDITOR_GUI_COLLAPSING_HEADER(NAME)                                \
    static bool isCollapsingHeader##NAME##Open = true;                    \
    if (!ImGui::CollapsingHeader(#NAME, &isCollapsingHeader##NAME##Open)) \
        return;

#define EDITOR_GUI_JSON                     \
    Json::Value jsonObject = ToJson();      \
    ImguiUtility::Edit("Json", jsonObject); \
    FromJson(jsonObject);

#else

#define EDITOR_GUI_DECL
#define EDITOR_GUI_DECL_VIRTUAL
#define EDITOR_GUI_DECL_OVERRIDE
#define EDITOR_GUI_IMPL(TYPE, BODY_WITH_BRACKETS)
#define EDITOR_GUI_COLLAPSING_HEADER(TYPE)
#define EDITOR_GUI_JSON

#endif // DEBUG_MODE
#endif