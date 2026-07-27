#ifndef GAME_SYSTEM_MANAGER_HPP
#define GAME_SYSTEM_MANAGER_HPP

#include <vector>

#define ADD_GAME_SYSTEM(INSTANCE) \
    const static bool is##INSTANCE##AddedToGameSystems = Engine::GameSystemManager::Instance().AddGameSystem(&INSTANCE);

#define gameSystemManager GameSystemManager::Instance()

namespace Engine {
class GameSystem;

class GameSystemManager {
    std::vector<GameSystem *> gameSystems; // does NOT have OWNERSHIP
public:
    // Singleton pattern
    static GameSystemManager &Instance();

    void Init();
    void Update();
    void Free();
#if DEBUG_MODE
    void InspectorEditorGui() const;
#endif

    bool AddGameSystem(GameSystem *gameSystem);
};
// extern GameSystemManager gameSystemManager;
} // namespace Engine

#endif