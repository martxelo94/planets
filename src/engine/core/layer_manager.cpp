
#include <stdexcept>

#include "layer_manager.hpp"
#include "core/json_utility.hpp"
#include "layer.hpp"
#include "debug.hpp"
#include "file_system.hpp"
#include "defines.hpp"

#if HOT_RELOAD
#include "input/keyboard_device.hpp"
#endif
#if DEBUG_MODE
#include <imgui.h>
#endif

#define JSON_PATH "json/scenes/scene_manager.json"

namespace Engine {

// SceneManager sceneManager; // Substituido por Singleton

LayerManager &LayerManager::Instance() {
    static LayerManager instance;
    return instance;
}

void LayerManager::Init() {
    FromFile(ResourcesPath(JSON_PATH).c_str());
    AddScene(startScene);
}

void LayerManager::Free() {
    ClearActiveLayers();
    ToFile(ResourcesPath(JSON_PATH).c_str());
}

void LayerManager::Update() {
#if HOT_RELOAD
    if (keyboard.Mod(GLFW_MOD_CONTROL) && keyboard.Triggered(GLFW_KEY_R)) {
        debug.info("[LayerManager] HOT RELOAD");
        ClearActiveLayers();
        AddScene(startScene);
    }
#endif
    for (const ActiveLayer &al : activeLayers)
        al.second->Update();
}

void LayerManager::Draw() const {
    for (const ActiveLayer &al : activeLayers)
        al.second->Draw();
}
void LayerManager::SetCurrentScene(const Scene &scene, bool resetCurrentLayers) {
    if (resetCurrentLayers) {
        ClearActiveLayers();
        AddScene(scene);
        return;
    }
    Scene toRemoveLayers = SceneDifference(scene, startScene);
    RemoveScene(toRemoveLayers);
    Scene notAddedLayers = SceneDifference(startScene, scene);
    AddScene(notAddedLayers);
}
bool LayerManager::AddLayerCreator(const std::string &key, CreateLayerFn fn) {
    const auto result = layerCreatorMap.insert({key, fn});
    if (!result.second) {
        printf("Scene with name '%s' could not be added to SceneManager", key.c_str());
    }
    return result.second;
}
void LayerManager::AddScene(const Scene &scene) {
    for (const std::string &layerName : scene)
        AddLayer(layerName);
}
void LayerManager::RemoveScene(const Scene &scene) {
    for (const std::string &layerName : scene)
        RemoveLayer(layerName);
}

void LayerManager::AddLayer(const std::string &layerName) {
    ActiveLayerVector::iterator it = FindActiveLayer(layerName);
    if (it != activeLayers.end()) {
        debug.warning("[LayerManager::AddLayer] '%s' named Layer already added", layerName.c_str());
        return;
    }
    try {
        CreateLayerFn fn = layerCreatorMap.at(layerName);
        activeLayers.emplace_back(layerName, fn());
        activeLayers.back().second->Init();
    } catch (const std::out_of_range &ex) {
        debug.warning("[LayerManager::AddLayer] '%s' named Layer creator not found", layerName.c_str());
    }
}
void LayerManager::RemoveLayer(const std::string &layerName) {
    ActiveLayerVector::iterator it = FindActiveLayer(layerName);
    if (it == activeLayers.end()) {
        debug.warning("[LayerManager::RemoveLayer] '%s' named Layer not found", layerName.c_str());
        return;
    }
    it->second->Free();
    activeLayers.erase(it);
}
LayerManager::ActiveLayerVector::iterator LayerManager::FindActiveLayer(const std::string &layerName) {
    ActiveLayerVector::iterator it = std::find_if(activeLayers.begin(), activeLayers.end(),
                                                  [&layerName](const ActiveLayer &al) {
                                                      return layerName == al.first;
                                                  });
    return it;
}
void LayerManager::ClearActiveLayers() {
    for (ActiveLayer &al : activeLayers)
        al.second->Free();
    activeLayers.clear();
}

// get scene names from b that are not in a
LayerManager::Scene LayerManager::SceneDifference(const Scene &a, const Scene &b) const {
    Scene sceneOfBNotInA;
    sceneOfBNotInA.reserve(a.size());
    for (const std::string &layerName : b) {
        Scene::const_iterator it = std::find(a.cbegin(), a.cend(), layerName);
        if (it != a.cend())
            continue;
        sceneOfBNotInA.push_back(layerName);
    }
    return sceneOfBNotInA;
}

#pragma region JSON

Json::Value LayerManager::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(startScene)] = JsonUtility::ToJson(startScene);
    return jsonObject;
}
void LayerManager::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(startScene)], startScene);
}

bool LayerManager::ToFile(const char *path) const {
    Json::Value jsonObject = ToJson();
    return JsonUtility::ToFile(path, jsonObject);
}
bool LayerManager::FromFile(const char *path) {
    Json::Value jsonObject = JsonUtility::FromFile(path);
    if (jsonObject.isNull())
        return false;
    FromJson(jsonObject);
    return true;
}
#pragma endregion

#pragma region EDITOR
#if DEBUG_MODE
void LayerManager::InpectorEditorGui() const {
    // ImGui::Begin("Inspector");
    for (const ActiveLayer &al : activeLayers)
        if (ImGui::CollapsingHeader(al.first.c_str())) {
            ImGui::PushID(al.first.c_str());
            // ImGui::PushItemWidth(10);
            al.second->Edit();
            // ImGui::PopItemWidth();
            ImGui::PopID();
        }
    // ImGui::End();
}

void LayerManager::Edit() {
    IMGUI_UTILITY_EDIT_JSON("Json")
    if (ImGui::BeginMenu("Add Scene")) {
        for (auto &p : layerCreatorMap) {
            if (!ImGui::MenuItem(p.first.c_str()))
                continue;
            AddLayer(p.first);
        }
        ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Remove Scene")) {
        for (auto &p : activeLayers) {
            if (!ImGui::MenuItem(p.first.c_str()))
                continue;
            RemoveLayer(p.first);
        }
        ImGui::EndMenu();
    }
    if (ImGui::Button("Make current Start Scene")) {
        Scene layerKeys;
        layerKeys.reserve(activeLayers.size());
        for (auto &p : activeLayers) {
            layerKeys.push_back(p.first);
        }
        startScene = std::move(layerKeys);
    }
}
#endif

#pragma endregion
} // namespace Engine