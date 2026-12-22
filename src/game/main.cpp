#include "core/file_system.hpp"
#include "engine/defines.hpp"
#include "engine/engine.hpp"
#include "engine/core/debug.hpp"

// #if DEBUG_MODE
// #include "unit_test/run.hpp"
// #endif

int main(int ac, char **av) {
    // #if DEBUG_MODE
    //     {
    //         int result = UnitTests::RunAllTests(ac, av);
    //         if (result != 0)
    //             return result;
    //     }
    // #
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