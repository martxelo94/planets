#include "core/file_system.hpp"
#include "engine/defines.hpp"
#include "engine/engine.hpp"
#include "engine/core/debug.hpp"

int main(int ac, char **av) {
    Engine::LoadFromFile(Engine::ResourcesPath().c_str());
    Engine::Init();
    //--------------------------------------------------------------------------------------
    Engine::debug.log(Engine::Debug::NONE, PRINT_SEPARATOR_STR);

    // Main game loop
    Engine::Loop();

    Engine::debug.log(Engine::Debug::NONE, PRINT_SEPARATOR_STR);

    // De-Initialization
    //--------------------------------------------------------------------------------------
    Engine::SaveToFile(Engine::ResourcesPath().c_str());
    Engine::Free();
    return 0;
}