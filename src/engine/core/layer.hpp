
#ifndef LAYER_HPP
#define LAYER_HPP

namespace Engine {
class Layer {
public:
    virtual ~Layer() = default;

    virtual void Init() = 0;
    virtual void Free() = 0;
    virtual void Update() = 0;
    virtual void Draw() = 0;

#if DEBUG_MODE
    virtual IMGUI_UTILITY_EDIT_DECL {};
#endif
};
} // namespace Engine

#endif