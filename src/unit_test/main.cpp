#include "run.hpp"
#include "engine/engine.hpp"

int main(int ac, char **av) {
    Engine::Init();
    int result =  UnitTests::RunAllTests(ac, av);
    Engine::Free();
    return result;
}