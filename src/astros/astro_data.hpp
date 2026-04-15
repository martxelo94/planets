#ifndef ASTRO_DATA_HPP
#define ASTRO_DATA_HPP

#include <string>
#include <vector>
#include "astro_type.hpp"

namespace TP{
    class AstroData{
        public:
        std::string name;
        std::string nameAlias;
        std::string path;   // Folder path format of the astro in the hierarchy
        
        // body attributes
        AstroType type;
        float mass;
        float density;
        float radius;
        // orbit attributes
        float orbitRadius;  // What is the distance to the parent astro
        float rocheRadius;  // Minimum distance to exist orbiting astros (https://en.wikipedia.org/wiki/Roche_limit)
        float gravityWellRadius;    // All astros inside should be orbiting this astro, sibling astros can't be generated closer than this (https://en.wikipedia.org/wiki/Hill_sphere)
        float startOffsetOrbitAngleRadians; // Where spawns around the parent astro
        float orbitSpeed; // Orbit speed in radians per second
        float rotationSpeed;

        // Hierarchy
        std::vector<AstroData> children; // Has ownership

        static AstroData Generate(float mass, int orbitDepth, AstroData* parentAstroData = nullptr, int childIndex = -1);
        static AstroData Generate(float mass);

        static void SaveToJson(AstroData *data, const char* filename);
        static AstroData LoadFromJson(const char* filename);

        void TreeComputeOrbitSpeed();
private:
        void SetProperties(float mass);
        
    };
}

#endif