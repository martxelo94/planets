#ifndef LAYER_MANAGER_HPP
#define LAYER_MANAGER_HPP

#include "json_utility.hpp"
#include <string>
#include <map>
#include <memory>
#include <vector>

#define ADD_LAYER(TYPE)                                         \
    Engine::Layer *Create##TYPE##Layer() { return new TYPE(); } \
    static bool isAddedToLayerManager = Engine::LayerManager::Instance().AddLayerCreator(#TYPE, Create##TYPE##Layer);

// admito que esto es un poco chapuza, pero no quiero llamar a Instance todo el rato...
// si en el futuro refactorizo todo por Singleton Pattern lo quitaré
#define layerManager LayerManager::Instance()

namespace Engine {
class Layer;

class LayerManager {
public:
    using CreateLayerFn = Layer *(*)(void);
    using Scene = std::vector<std::string>;

private:
    using ActiveLayer = std::pair<std::string, std::unique_ptr<Layer>>;
    using ActiveLayerVector = std::vector<ActiveLayer>;
    ActiveLayerVector activeLayers;
    Scene startScene;
    std::map<std::string, CreateLayerFn> layerCreatorMap;

#pragma region LayerManager
public:
    // Singleton pattern
    static LayerManager &Instance();

    void Init();
    void Free();
    void Update();
    void Draw() const;
#if DEBUG_MODE
    void InpectorEditorGui() const;
    void EditorGui(); // calls ImGui funcitons, only DEBUG_MODE
#endif
    void SetCurrentScene(const Scene &scene, bool resetCurrentLayers = false);
    bool AddLayerCreator(const std::string &key, CreateLayerFn fn);

#pragma endregion
private:
    void AddScene(const Scene &scene);
    void RemoveScene(const Scene &scene);

    void AddLayer(const std::string &layerName);
    void RemoveLayer(const std::string &layerName);
    ActiveLayerVector::iterator FindActiveLayer(const std::string &layerName);

    // get scene names from b that are not in a
    Scene SceneDifference(const Scene &a, const Scene &b) const;

    void ClearActiveLayers();

    JSON_PARSE_DECL(LayerManager);
    JSON_FILE_IO_DECL(LayerManager);
};
// extern SceneManager sceneManager;    // Substituido por Singleton
} // namespace Engine

#endif