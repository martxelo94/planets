#ifndef ASTRO_DATA_HPP
#define ASTRO_DATA_HPP

#include "../utility/json_utility.hpp"
#include "astro_type.hpp"
#include <string>
#include <vector>

namespace TP {
class AstroData {
public:
  std::string name;
  std::string nameAlias;
  std::string path; // Folder path format of the astro in the hierarchy

  // body attributes
  AstroType type;
  float mass;
  float density;
  float radius;
  // orbit attributes
  float orbitRadius;       // What is the distance to the parent astro
  float rocheRadius;       // Minimum distance to exist orbiting astros
                           // (https://en.wikipedia.org/wiki/Roche_limit)
  float gravityWellRadius; // All astros inside should be orbiting this astro,
                           // sibling astros can't be generated closer than this
                           // (https://en.wikipedia.org/wiki/Hill_sphere)
  float startOffsetOrbitAngleRadians; // Where spawns around the parent astro
  float orbitSpeed;                   // Orbit speed in radians per second
  float rotationSpeed;

  // Hierarchy
  std::vector<AstroData> children; // Has ownership

  static AstroData Generate(float mass, int orbitDepth,
                            AstroData *parentAstroData = nullptr,
                            int childIndex = -1);

  void TreeComputeOrbitSpeed();

private:
  void SetProperties(float mass);

  public:
  JSON_PARSE_DECL(AstroData)
};
} // namespace TP
JSON_PARSE_C_DECL(TP::AstroData)

#endif