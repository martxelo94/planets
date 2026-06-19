#define ASSET_LIBRARY_HPP // DESACTIVADO
#ifndef ASSET_LIBRARY_HPP
#define ASSET_LIBRARY_HPP

#include <map>
#include <stdexcept>
#include <string>

#define MESH_SPHERE_HIGH_RES "sphere_high_res"
#define MESH_SPHERE_LOW_RES "sphere_low_res"
#define MATERIAL_DEFAULT "default"
#define SHADER_STAR_SYSTEM_LIGHTING "sslight"
#define SHADER_PLANET_LIGHTING "plight"

namespace TP {
class AssetLibrary {
  template <typename T> using AssetMap = std::map<std::string, T>;
  AssetMap<Mesh> meshes;
  AssetMap<Material> materials;
  AssetMap<Model> models;
  AssetMap<Shader> shaders;

public:
  void Initialize();
  void Free();

  // MESH
  bool Add(const std::string &key, const Mesh &mesh);
  bool RemoveMesh(const std::string &key);
  Mesh *GetMesh(const std::string &key);
  // MATERIAL
  bool Add(const std::string &key, const Material &material);
  bool RemoveMaterial(const std::string &key);
  Material *GetMaterial(const std::string &key);
  // MODEL
  bool Add(const std::string &key, const Model &model);
  bool RemoveModel(const std::string &key);
  Model *GetModel(const std::string &key);
  // SHADER
  bool Add(const std::string &key, const Shader &shader);
  bool RemoveShader(const std::string &key);
  Shader *GetShader(const std::string &key);

private:
  template <typename T>
  void FreeMap(AssetMap<T> &assetMap, void (*unloadFn)(T)) {
    for (auto it = assetMap.cbegin(); it != assetMap.cend(); ++it) {
      unloadFn(it->second);
    }
    assetMap.clear();
  }
  template <typename T>
  bool Add(const std::string &key, const T &asset, AssetMap<T> &assetMap) {
    auto result = assetMap.insert({key, asset});
    return result.second;
  }
  template <typename T>
  bool Remove(const std::string &key, AssetMap<T> &assetMap,
              void (*unloadFn)(T)) {
    try {
      T &a = assetMap.at(key);
      unloadFn(a);
      return true;
    } catch (const std::out_of_range &ex) {
      return false;
    }
  }
  template <typename T> T *Get(const std::string &key, AssetMap<T> &assetMap) {
    try {
      return &assetMap.at(key);
    } catch (const std::out_of_range &ex) {
      return nullptr;
    }
  }
};
extern AssetLibrary assets;
} // namespace TP

#endif