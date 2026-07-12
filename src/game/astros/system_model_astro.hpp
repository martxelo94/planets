#ifndef SYSTEM_MODEL_ASTRO_HPP
#define SYSTEM_MODEL_ASTRO_HPP

#include "engine/math/types.hpp"
#include "engine/graphics/color.hpp"
#include "untiled_astro_instance.hpp"
#include <vector>


namespace Game {
class SystemModelAstro {
  public:
  UntiledAstroInstance &instance;

  SystemModelAstro *parent = nullptr;
  std::vector<SystemModelAstro *> children; // DO NOT HAVE OWNERSHIP!
private:
  // Transform* parentTransform;
  // std::vector<Transform*> childrenTransform;

  // position relative to parent
  // float orbitRadius;

  // model attributes
  float _modelOrbitRadius = 0;
  float _modelBodySize = -1;
  float _modelBodySizeMiniaturized = -1;
  float _currentModelBodySize = -1;
  bool _isMiniaturized = false;

  int _treeLevel = 0;

public:
  SystemModelAstro(UntiledAstroInstance &instance);
  ~SystemModelAstro();

  void AddChild(SystemModelAstro &childSystemModelAstro);
  // void SetTransformParent(SystemModelAstro* parentTransform);
  void CreateOrbitLine();
  void SetModelOrbitRadius(float orbitRadius);
  // void SetModelBodySize(float size);
  // void SetModelBodySizeMiniaturized(float size);
  // void SetBodySize();
  // void SetMiniaturized(bool isMiniaturized);
  Engine::Color32 GetOrbitColor(float orbitRadius);
  
  SystemModelAstro* GetChildWithSmallestModelBodySize() const;
  // void MakeCenterOfSystem();
  // void RepositionOrbits(float time);
  // bool CheckEveryAstroParentingCorrect();
  Engine::vec2 GetOrbitLocalPosition2D(float time) const;
  Engine::vec3 GetOrbitLocalPosition3D(float time) const;
  Engine::vec2 GetOrbitWorldPosition2D(float time) const;
  Engine::vec3 GetOrbitWorldPosition3D(float time) const;
  std::string GetTreePath() const;
  const SystemModelAstro* FindByPath(const std::string &path, size_t pathSearchPos = 0) const;
  const SystemModelAstro* FindChildByName(const std::string &name) const;

  void DrawTree(int treeDepth) const;
  void Draw(int treeDepth) const;
  void UpdateOrbitPosition(int treeDepth, float time, Engine::vec3 parentPos);
  void DrawOrbitLine(int treeDepth) const;
  private:
  void DrawOrbitLine(const SystemModelAstro& astro) const;
};
} // namespace TP

#endif