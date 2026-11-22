#ifndef ASTRO_DATA_HPP
#define ASTRO_DATA_HPP

#include "engine/core/json_utility.hpp"
#include "astro_type.hpp"
#include <string>
#include <vector>

namespace Game {
class AstroData {
public:
  std::string name;
  std::string nameAlias;
  std::string path; // Folder path format of the astro in the hierarchy

  // body attributes
  AstroType type = AstroType::Count;
  float mass = 0.0f;
  float density = 0.0f;
  float radius = 0.0f;
  // orbit attributes
  float orbitRadius = 0.0f;       // What is the distance to the parent astro
  float rocheRadius = -1.0f;       // Minimum distance to exist orbiting astros
                           // (https://en.wikipedia.org/wiki/Roche_limit)
  float gravityWellRadius = -1.0f ; // All astros inside should be orbiting this astro,
                           // sibling astros can't be generated closer than this
                           // (https://en.wikipedia.org/wiki/Hill_sphere)
  float startOffsetOrbitAngleRadians = 0.0f; // Where spawns around the parent astro
  float orbitSpeed = 0.0f;                   // Orbit speed in radians per second
  float rotationSpeed = 0.0f;               // radians per second

  // Hierarchy
  std::vector<AstroData> children; // Has ownership

  static AstroData Generate(float mass, int orbitDepth);

  // void TreeComputeOrbitSpeed();
  void AddChild(AstroData &&astroData);
  void AddChild(const AstroData &astroData);
  const AstroData* FindByPath(const std::string &path, size_t pathSearchPos = 0) const;
  const std::string GetChildName(int childIndex) const;
  int GetTreeAstroCount() const;

private:
  void SetProperties(float mass);

public:
  JSON_PARSE_DECL
};
} // namespace TP
#endif