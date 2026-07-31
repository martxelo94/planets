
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

    EDITOR_GUI_DECL_VIRTUAL
};
} // namespace Engine

#endif