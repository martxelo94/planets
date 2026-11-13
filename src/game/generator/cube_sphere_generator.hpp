#ifndef CUBE_SPHERE_GENERATOR_HPP
#define CUBE_SPHERE_GENERATOR_HPP

#include "engine/math/delaunay.hpp"
#include "engine/core/range.hpp"

namespace Game {

class CubeSphereGenerator {
    uint16_t faceGridSize = 1; // cuantas casillas de ancho y alto en cada cara del cubo
    float radius = 0;          // radius of the sphere

    float randomPointMoveScale = 0; // cuanto se mueve el punto de su posicion original
    // se mueve en direccion aleatoria hacia sus puntos adyacentes
    bool randomizeEdges = false;
    Engine::Range<uint8_t> edgeCountRange; // a cuantos puntos se puede conectar cada punto

    std::vector<Engine::vec3> points;
    Engine::Math::Delaunay delaunay;

public:
    void Generate();

    JSON_PARSE_DECL

#if DEBUG_MODE
    IMGUI_UTILITY_EDIT_DECL;
#endif
};

} // namespace Game

#endif