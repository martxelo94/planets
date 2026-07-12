#include "game_system_manager.hpp"
#include "game_system.hpp"

#include <algorithm>

namespace Engine {

GameSystemManager &GameSystemManager::Instance() {
    static GameSystemManager instance;
    return instance;
}

void GameSystemManager::Init() {
    for (int i = 0; i < gameSystems.size(); ++i)
        gameSystems[i]->Init();
}

void GameSystemManager::Free() {
    for (int i = 0; i < gameSystems.size(); ++i)
        gameSystems[i]->Free();
}

bool GameSystemManager::AddGameSystem(GameSystem *gameSystem) {
    if (std::find(gameSystems.cbegin(), gameSystems.cend(), gameSystem) != gameSystems.cend()) {
        return false;
    }
    gameSystems.push_back(gameSystem);
    return true;
}
} // namespace Engine