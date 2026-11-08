#ifndef GAME_SYSTEM_HPP
#define GAME_SYSTEM_HPP

namespace Engine {
class GameSystem {
public:
    virtual void Init() = 0;
    virtual void Free() = 0;
    virtual void Update() {}

#if DEBUG_MODE
    virtual IMGUI_UTILITY_EDIT_DECL = 0;
#endif
};
} // namespace Engine

#endif