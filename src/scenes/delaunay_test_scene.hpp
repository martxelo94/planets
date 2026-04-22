#ifndef DELAUNAY_TEST_SCENE_HPP
#define DELAUNAY_TEST_SCENE_HPP

#include "scene.hpp"
#include "../generator/point_sphere_simulation.hpp"
namespace TP
{

    class DelaunayTestScene : public Scene
    {
        Camera3D camera;
        PointSphereSimulation pointSphereSimulation;
        int maxAcceptableTileNeighbors = 8;
        int currentPoints = -1;
        int minPoints;
        int maxPoints;
        int step = 1;
        bool startOnPlay = false;
        bool saveResults = true;
        bool repeatSimulationForFailedPoints = true;

        

    public:
        virtual void Initialize();
        virtual void Free();
        virtual void Update();
        virtual void Draw();
        virtual void DrawGui();

    private:
        void StartToSimulateAll();
        void OnSimulateAllStop();
        void StartToSimulateCurrent();
        void OnSimulateCurrentStop();
        bool GeneratePlanetPointData();
        void RemakeAllTriangulations();
    };
}

#endif