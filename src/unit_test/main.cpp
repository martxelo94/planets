#include "run.hpp"
#include "engine/engine.hpp"
#include "engine/core/file_system.hpp"

int main(int ac, char **av) {
    Engine::LoadFromFile(Engine::ResourcesPath().c_str());
    Engine::Init();
    int result = UnitTests::RunAllTests(ac, av);
    Engine::SaveToFile(Engine::ResourcesPath().c_str());
    Engine::Free();
    return result;
}