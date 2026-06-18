#include "mesh.hpp"
#include "engine/defines.hpp"

namespace Engine {

bool Mesh::Validate() const {
  const size_t vertexCount = positions.size();
  if (vertexCount == 0)
    return false;
  if (!normals.empty() && normals.size() != vertexCount)
    return false;
  if (!tangents.empty() && tangents.size() != vertexCount)
    return false;
  if (!bitangents.empty() && bitangents.size() != vertexCount)
    return false;
  if (!uvs.empty() && uvs.size() != vertexCount)
    return false;
  if (!colors.empty() && colors.size() != vertexCount)
    return false;
  if (!boneWeights.empty() && boneWeights.size() != vertexCount)
    return false;
  if (!boneIndices.empty() && boneIndices.size() != vertexCount)
    return false;
  if (indices.empty())
    return false;
  return true;
}

Json::Value Mesh::ToJson() const {
  Json::Value jsonObject = Json::Value(Json::objectValue);
  jsonObject[VAR_NAME(positions)] = JsonUtility::ToJson(positions);
  jsonObject[VAR_NAME(normals)] = JsonUtility::ToJson(normals);
  jsonObject[VAR_NAME(tangents)] = JsonUtility::ToJson(tangents);
  jsonObject[VAR_NAME(bitangents)] = JsonUtility::ToJson(bitangents);
  jsonObject[VAR_NAME(uvs)] = JsonUtility::ToJson(uvs);
  jsonObject[VAR_NAME(colors)] = JsonUtility::ToJson(colors);
  jsonObject[VAR_NAME(boneWeights)] = JsonUtility::ToJson(boneWeights);
  jsonObject[VAR_NAME(boneIndices)] = JsonUtility::ToJson(boneIndices);
  jsonObject[VAR_NAME(indices)] = JsonUtility::ToJson(indices);
  return jsonObject;
}
void Mesh::FromJson(const Json::Value &jsonObject) {
  JsonUtility::FromJson(jsonObject[VAR_NAME(positions)], &positions);
  JsonUtility::FromJson(jsonObject[VAR_NAME(normals)], &normals);
  JsonUtility::FromJson(jsonObject[VAR_NAME(tangents)], &tangents);
  JsonUtility::FromJson(jsonObject[VAR_NAME(bitangents)], &bitangents);
  JsonUtility::FromJson(jsonObject[VAR_NAME(uvs)], &uvs);
  JsonUtility::FromJson(jsonObject[VAR_NAME(colors)], &colors);
  JsonUtility::FromJson(jsonObject[VAR_NAME(boneWeights)], &boneWeights);
  JsonUtility::FromJson(jsonObject[VAR_NAME(boneIndices)], &boneIndices);
  JsonUtility::FromJson(jsonObject[VAR_NAME(indices)], &indices);
}

bool Mesh::ToFile(const char *path) const {
  Json::Value jsonObject = ToJson();
  return JsonUtility::ToFile(path, jsonObject);
}
bool Mesh::FromFile(const char *path) {
  Json::Value jsonObject = JsonUtility::FromFile(path);
  if (jsonObject.isNull())
    return false;
  FromJson(jsonObject);
  return true;
}
} // namespace Engine