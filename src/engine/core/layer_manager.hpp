#ifndef LAYER_MANAGER_HPP
#define LAYER_MANAGER_HPP

#include "json_utility.hpp"
#include <string>
#include <map>
#include <memory>
#include <vector>

#define ADD_LAYER(TYPE)                                                                       \
    Engine::LayerManager::LayerPtr Create##TYPE##Layer() { return std::make_unique<TYPE>(); } \
    static bool isAddedToLayerManager = Engine::LayerManager::Instance().AddLayerCreator(#TYPE, Create##TYPE##Layer);

// admito que esto es un poco chapuza, pero no quiero llamar a Instance todo el rato...
// si en el futuro refactorizo todo por Singleton Pattern lo quitaré
#define layerManager LayerManager::Instance()

namespace Engine {
class Layer;

class LayerManager {
public:
    using LayerPtr = std::unique_ptr<Layer>;
    using CreateLayerFn = LayerPtr (*)(void);
    using Scene = std::vector<std::string>;

private:
    using ActiveLayer = std::pair<std::string, LayerPtr>;
    using ActiveLayerVector = std::vector<ActiveLayer>;
    ActiveLayerVector activeLayers;
    Scene startScene;
    std::vector<Scene> scenes;
    std::map<std::string, CreateLayerFn> layerCreatorMap;
    bool useLastSceneAsStartScene = false;
#pragma region LayerManager
public:
    // Singleton pattern
    static LayerManager &Instance();

    void Init();
    void Free();
    void Update();
    void Draw() const;

    void SetCurrentScene(const Scene &scene, bool resetCurrentLayers = false);
    bool AddLayerCreator(const std::string &key, CreateLayerFn fn);
#pragma endregion
private:
    void AddActiveScene();
    Scene GetActiveScene() const;
    void OpenScene(const Scene &scene);
    void CloseScene(const Scene &scene);

    void AddLayer(const std::string &layerName);
    void RemoveLayer(const std::string &layerName);
    ActiveLayerVector::iterator FindActiveLayer(const std::string &layerName);

    // get scene names from b that are not in a
    Scene SceneDifference(const Scene &a, const Scene &b) const;

    void ClearActiveLayers();

    JSON_PARSE_DECL;

public:
    JSON_FILE_IO_DECL;

#if DEBUG_MODE
public:
    void InpectorEditorGui() const;
    IMGUI_UTILITY_EDIT_DECL;
#endif
};
// extern SceneManager sceneManager;    // Substituido por Singleton
} // namespace Engine

#endif