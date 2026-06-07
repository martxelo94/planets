#ifndef SYSTEM_MODEL_ASTRO_HPP
#define SYSTEM_MODEL_ASTRO_HPP

#include "untiled_astro_instance.hpp"
#include <vector>

namespace TP {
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
  float modelOrbitRadius = 0;
  float modelBodySize = -1;
  float modelBodySizeMiniaturized = -1;
  float currentModelBodySize = -1;
  bool isMiniaturized = false;

public:
  SystemModelAstro(UntiledAstroInstance &instance);
  ~SystemModelAstro();

  void AddChild(SystemModelAstro *childSystemModelAstro);
  // void SetTransformParent(SystemModelAstro* parentTransform);
  void CreateOrbitLine();
  void SetModelOrbitRadius(float orbitRadius);
  void SetModelBodySize(float size);
  void SetModelBodySizeMiniaturized(float size);
  void SetBodySize();
  void SetMiniaturized(bool isMiniaturized);
  Color GetOrbitColor(float orbitRadius);
  
  SystemModelAstro* GetChildWithSmallestModelBodySize() const;
  // void MakeCenterOfSystem();
  // void RepositionOrbits(float time);
  // bool CheckEveryAstroParentingCorrect();
  Vector2 GetOrbitLocalPosition2D(float time) const;
  Vector3 GetOrbitLocalPosition3D(float time) const;
  Vector2 GetOrbitWorldPosition2D(float time) const;
  Vector3 GetOrbitWorldPosition3D(float time) const;
  std::string GetTreePath() const;
  const SystemModelAstro* FindByPath(const std::string &path, size_t pathSearchPos = 0) const;
  const SystemModelAstro* FindChildByName(const std::string &name) const;

  void Draw(int treeDepth) const;
  void UpdateOrbitPosition(int treeDepth, float time, Vector3 parentPos);
  void DrawOrbitLine(int treeDepth) const;
  private:
  void DrawOrbitLine(const SystemModelAstro& astro) const;
};
} // namespace TP

#endif