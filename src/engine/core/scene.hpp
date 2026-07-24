
#ifndef SCENE_HPP
#define SCENE_HPP

#if !NDEBUG
#define EDITOR_GUI_DECL void EditorGui() override;
#define EDITOR_GUI_IMPL(TYPE, BODY) \
    void TYPE::EditorGui() { BODY }
#else
#define EDITOR_GUI_DECL
#define EDITOR_GUI_IMPL(TYPE, BODY)
#endif

namespace Engine {
class Scene {
public:
    // Scene() = default;
    virtual ~Scene() = default;

    virtual void Init() = 0;
    virtual void Free() = 0;
    virtual void Update() = 0;
    virtual void Draw() = 0;
#if !NDEBUG
    virtual void EditorGui() {} // calls ImGui funcitons, only DEBUG_MODE
#endif
};
} // namespace Engine

#endif