#ifndef GAME_SYSTEM_HPP
#define GAME_SYSTEM_HPP

namespace Engine {
class GameSystem {
public:
    virtual void Init() = 0;
    virtual void Free() = 0;
    virtual void Update() {}

    EDITOR_GUI_DECL_VIRTUAL
};
} // namespace Engine

#endif