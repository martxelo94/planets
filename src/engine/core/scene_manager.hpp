#ifndef SCENE_MANAGER_HPP
#define SCENE_MANAGER_HPP

#include "json_utility.hpp"
#include <string>
#include <map>

#define ADD_SCENE(TYPE)                                         \
    Engine::Scene *Create##TYPE##Scene() { return new TYPE(); } \
    static bool isAddedToSceneManager = Engine::SceneManager::Instance().AddSceneCreator(#TYPE, Create##TYPE##Scene);


#define SCENE_CREATOR(SCENE_NAME) \
Engine::Scene *Create##SCENE_NAME##Scene() { return new SCENE_NAME(); }\
struct SceneCreator \
{\
    SceneCreator(){\
        Engine::SceneManager::Instance().AddSceneCreator(#SCENE_NAME, Create##SCENE_NAME##Scene);\
    }\
};\
SceneCreator creator;
    
// admito que esto es un poco chapuza, pero no quiero llamar a Instance todo el rato...
// si en el futuro refactorizo todo por Singleton Pattern lo quitaré
#define sceneManager SceneManager::Instance()

namespace Engine {
class Scene;

class SceneManager {
public:
    using CreateSceneFn = Scene *(*)(void);

private:
    Scene *currentScene = nullptr;
    std::string currentSceneName;
    std::map<std::string, CreateSceneFn> sceneCreatorMap;

#pragma region Scene
public:
    // Singleton pattern
    static SceneManager &Instance();

    void Init();
    void Free();
    void Update();
    void Draw();

    void SetCurrentScene(const std::string &sceneName);
    bool AddSceneCreator(const std::string &key, CreateSceneFn fn);

#pragma endregion
private:
    void InitScene();
    void FreeScene();

    JSON_FILE_IO_DECL(SceneManager);
};
// extern SceneManager sceneManager;    // Substituido por Singleton
} // namespace Engine

#endif