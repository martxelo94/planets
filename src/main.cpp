#include "engine/defines.hpp"
#include "engine/engine.hpp"
#include "engine/core/debug.hpp"
// GAME INCLUDES
#include "game/generator/generator.hpp"
#include "game/physics/physics.hpp"

#if DEBUG_MODE
#include <CppUTest/CommandLineTestRunner.h>
#endif

int main(int ac, char **av) {
#if DEBUG_MODE
    {
        int result = CommandLineTestRunner::RunAllTests(ac, av);
        if (result != 0)
            return result;
    }
#endif
    Engine::Init();
    //--------------------------------------------------------------------------------------
    // GAME SYSTEMS
    Game::physics.Init();
    Game::generator.Init();

    Engine::debug.log(Engine::Debug::NONE, PRINT_SEPARATOR_STR);

    // Main game loop
    Engine::Loop();

    Engine::debug.log(Engine::Debug::NONE, PRINT_SEPARATOR_STR);

    // De-Initialization
    //--------------------------------------------------------------------------------------

    // GAME SYSTEMS
    Game::physics.Free();
    Game::generator.Free();

    Engine::Free();
    return 0;
}
