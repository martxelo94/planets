#include "game_system_manager.hpp"
#include "game_system.hpp"
#include "defines.hpp"

#include <algorithm>
#include <imgui.h>

#if HOT_RELOAD
#include "input/keyboard_device.hpp"
#endif

namespace Engine {

GameSystemManager &GameSystemManager::Instance() {
    static GameSystemManager instance;
    return instance;
}

void GameSystemManager::Init() {
    for (GameSystem *gs : gameSystems)
        gs->Init();
}
void GameSystemManager::Update() {
#if HOT_RELOAD
    if (keyboard.Mod(GLFW_MOD_CONTROL) && keyboard.Triggered(GLFW_KEY_R)) {
        // Free();  // no queremos guardar
        Init();
    }
#endif
for (GameSystem *gs : gameSystems)
        gs->Update();
}

void GameSystemManager::Free() {
    for (GameSystem *gs : gameSystems)
        gs->Free();
}
#if DEBUG_MODE
void GameSystemManager::InspectorEditorGui() const {
    // ImGui::Begin("Game Systems Inspector");
    for (GameSystem *gs : gameSystems)
        gs->Edit();
    // ImGui::End();
}
#endif
bool GameSystemManager::AddGameSystem(GameSystem *gameSystem) {
    if (std::find(gameSystems.cbegin(), gameSystems.cend(), gameSystem) != gameSystems.cend()) {
        return false;
    }
    gameSystems.push_back(gameSystem);
    return true;
}
} // namespace Engine