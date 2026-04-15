#include "astro_data.hpp"
#include <raylib.h>
namespace TP {

AstroData AstroData::Generate(float mass, int orbitDepth,
                              AstroData *parentAstroData, int childIndex) {
  AstroData astroData = Generate(mass);
  if(childIndex >= 0)
  astroData.name += (char)('A' + childIndex);
astroData.path = parentAstroData == nullptr? astroData.name : TextFormat("%s/%s", parentAstroData->path.c_str(), astroData.name.c_str());

if(orbitDepth > 0 && mass > )
}
AstroData AstroData::Generate(float mass) {}

void AstroData::SaveToJson(AstroData *data, const char *filename) {}
AstroData AstroData::LoadFromJson(const char *filename) {}

void AstroData::TreeComputeOrbitSpeed() {}

void AstroData::SetProperties(float mass) {}

} // namespace TP
