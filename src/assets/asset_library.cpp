#include "asset_library.hpp"

#define SPHERE_LOW_RES_RINGS 12
#define SPHERE_LOW_RES_SLICES 20

#define SPHERE_HIGH_RES_RINGS SPHERE_LOW_RES_RINGS * 2
#define SPHERE_HIGH_RES_SLICES SPHERE_LOW_RES_SLICES * 2

namespace TP {
// AssetLibrary assets;

// void AssetLibrary::Initialize() {
//   // DEFAULT MESHES
//   if (Add(MESH_SPHERE_LOW_RES,
//           GenMeshSphere(1.0f, SPHERE_LOW_RES_RINGS, SPHERE_LOW_RES_SLICES))) {
//     Mesh *m = GetMesh(MESH_SPHERE_LOW_RES);
//     UploadMesh(m, false);
//   }
//   if (Add(MESH_SPHERE_HIGH_RES,
//           GenMeshSphere(1.0f, SPHERE_HIGH_RES_RINGS, SPHERE_HIGH_RES_SLICES))) {
//     Mesh *m = GetMesh(MESH_SPHERE_HIGH_RES);
//     UploadMesh(m, false);
//   }

//   // DEFAULT
//   Add(MATERIAL_DEFAULT, LoadMaterialDefault());
// }
// void AssetLibrary::Free() {
//   FreeMap(meshes, UnloadMesh);
//   FreeMap(materials, UnloadMaterial);
//   FreeMap(models, UnloadModel);
//   FreeMap(shaders, UnloadShader);
// }
// // MESH
// bool AssetLibrary::Add(const std::string &key, const Mesh &mesh) {
//   return Add(key, mesh, meshes);
// }
// bool AssetLibrary::RemoveMesh(const std::string &key) {
//   return Remove(key, meshes, UnloadMesh);
// }
// Mesh *AssetLibrary::GetMesh(const std::string &key) { return Get(key, meshes); }
// // MATERIAL
// bool AssetLibrary::Add(const std::string &key, const Material &material) {
//   return Add(key, material, materials);
// }
// bool AssetLibrary::RemoveMaterial(const std::string &key) {
//   return Remove(key, materials, UnloadMaterial);
// }
// Material *AssetLibrary::GetMaterial(const std::string &key) {
//   return Get(key, materials);
// }
// // MODEL
// bool AssetLibrary::Add(const std::string &key, const Model &model) {
//   return Add(key, model, models);
// }
// bool AssetLibrary::RemoveModel(const std::string &key) {
//   return Remove(key, models, UnloadModel);
// }
// Model *AssetLibrary::GetModel(const std::string &key) {
//   return Get(key, models);
// }
// // SHADER
// bool AssetLibrary::Add(const std::string &key, const Shader &shader) {
//   return Add(key, shader, shaders);
// }
// bool AssetLibrary::RemoveShader(const std::string &key) {
//   return Remove(key, shaders, UnloadShader);
// }
// Shader *AssetLibrary::GetShader(const std::string &key) {
//   return Get(key, shaders);
// }

} // namespace TP