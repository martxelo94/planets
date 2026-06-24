#if 0 && !NDEBUG

#include "engine/core/debug.hpp"
#include "engine/core/random.hpp"
#include "engine/defines.hpp"
#include "engine/math/delaunay.hpp"
#include "engine/math/spherical_delaunay.hpp"
#include "engine/core/window.hpp"
#include "engine/graphics/color.hpp"
#include "engine/graphics/primitive.hpp"
#include "engine/graphics/text.hpp"
#include "engine/core/scene.hpp"
#include "engine/core/scene_manager.hpp"
#include "engine/engine.hpp"
#include <CppUTest/TestHarness.h>
#include <iostream>
#include <vector>

#define MAX_POINTS_TEST 100
#define TAKE_SCREENSHOT 1

using namespace Engine;
using namespace Engine::Math;

#pragma region UTILITY

#if TAKE_SCREENSHOT

void DrawLines(const std::vector<Delaunay::LongIndexType> &edges,
               const std::vector<vec2> &points, float scale, vec2 windowSize,
               Color color) {
    for (int i = 0; i < edges.size(); ++i) {
        Delaunay::IndexType i0, i1;
        Delaunay::SplitLongIndexType(edges[i], &i0, &i1);
        vec2 p0 = points[i0] * scale;
        p0.x += windowSize.x * 0.5f;
        p0.y = windowSize.y * 0.5f - p0.y;
        vec2 p1 = points[i1] * scale;
        p1.x += windowSize.x * 0.5f;
        p1.y = windowSize.y * 0.5f - p1.y;
        primitive.DrawLine({p0, p1}, color);
        vec2 mid = glm::mix(p0, p1, 0.5f);
        text.Draw(TextFormat("(%i,%i)", i0, i1), mid, 10, Color32::blue);
    }
    for (int i = 0; i < points.size(); ++i) {
        vec2 p0 = points[i] * scale;
        p0.x += windowSize.x * 0.5f;
        p0.y = windowSize.y * 0.5f - p0.y;
        primitive.DrawCircle(p0, 5, Color32::blue);
        text.Draw(TextFormat("%i", i), p0, 10, color);
    }
}

class ScreenshotScene : public Engine::Scene{


  void Init() override{}

  void Free() override{}

  void Update() override{}

  void Draw() override{}

  void DrawGui() override{}
};
#endif
bool CheckEdgesNotIntersecting(const Delaunay &delaunay, float scale,
                               const char *screenshotName) {
    const Delaunay::Data &data = delaunay.GetData();
    const Delaunay::VectorLongIndexType &longIndexEdges =
        delaunay.GetLongIndexEdges();
    std::vector<std::pair<Delaunay::LongIndexType, Delaunay::LongIndexType>>
        intersectingEdgePairs =
            delaunay.GetIntersectingEdgeIndexPairs(longIndexEdges);
    Delaunay::VectorLongIndexType intersectingEdges;
    intersectingEdges.reserve(intersectingEdgePairs.size() * 2);
    // comprobar intersecciones
    for (int i = 0; i < intersectingEdgePairs.size(); ++i) {
        intersectingEdges.push_back(intersectingEdgePairs[i].first);
        intersectingEdges.push_back(intersectingEdgePairs[i].second);
    }
#if TAKE_SCREENSHOT
    // TAKE SCREENSHOT
    {
      ScreenshotScene screenshotScene;
        debug.SetLogLevel(Debug::NONE);
        Engine::Init();
        Engine::sceneManager.SetCurrentScene(&screenshotScene);
        const vec2 windowSize = {1080, 1080};
        window.Resize(windowSize);
        debug.SetLogLevel(Debug::ALL);
        while (!window.ShouldClose()) {
            // if (IsKeyPressed(KEY_S)){
            //   break;
            // }
            DrawLines(longIndexEdges, delaunay.GetPoints(), scale, windowSize, Color32::black);
            DrawLines(intersectingEdges, delaunay.GetPoints(), scale, windowSize,
                      Color32::red);
            // DrawText("Press key 's' to take a screenshot..", 200, 200, 20, GRAY);
        }
        window.Screenshot(screenshotName);
        debug.SetLogLevel(Debug::NONE);
        Engine::sceneManager.SetCurrentScene(nullptr);
        Engine::Free();
        debug.SetLogLevel(Debug::ALL);
    }
#endif
    if (!intersectingEdges.empty()) {
        debug.error("Delaunay triangulation wrong for %i points:",
                    delaunay.GetPoints().size());
        for (int i = 0; i < intersectingEdgePairs.size(); ++i) {
            Delaunay::IndexType i0, i1, i2, i3;
            Delaunay::SplitLongIndexType(intersectingEdgePairs[i].first, &i0, &i1);
            Delaunay::SplitLongIndexType(intersectingEdgePairs[i].second, &i2, &i3);

            std::cout << TextFormat("Edge {%i,%i} intersects with {%i,%i}", i0, i1,
                                    i2, i3)
                      << std::endl;
        }
        return false;
    }
    return true;
}
#pragma endregion

#pragma region TESTS

TEST_GROUP(DelaunayTestGroup){};

TEST(DelaunayTestGroup, FailTooFewPoints) {
    std::vector<vec2> points = {{0, 0}, {1, 1}};
    Delaunay delaunay = Delaunay(points);
    // must fail
    bool result = delaunay.Incremental();
    CHECK(!result);
}
TEST(DelaunayTestGroup, FailDegenerateTriangle) {
    std::vector<vec2> points = {{-1, 0}, {0, 0}, {1, 0}};
    Delaunay delaunay = Delaunay(points);
    // must fail
    bool result = delaunay.Incremental();
    CHECK(!result);
}

TEST(DelaunayTestGroup, TriangulateOneTriangle) {
    std::vector<vec2> points = {{-1, 0}, {1, 0}, {0, sqrt(4.0f - 1)}};
    Delaunay delaunay = Delaunay(points);
    bool result = delaunay.Incremental();
    CHECK(result);
    result =
        CheckEdgesNotIntersecting(delaunay, 100, "TriangulateOneTriangle.jpg");
    CHECK(result);
}

TEST(DelaunayTestGroup, TriangulateSquare) {
    std::vector<vec2> points = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
    Delaunay delaunay = Delaunay(points);
    bool result = delaunay.Incremental();
    CHECK(result);
    result = CheckEdgesNotIntersecting(delaunay, 100, "TriangulateSquare.jpg");
    CHECK(result);
}

TEST(DelaunayTestGroup, InsertPointOnEdge) {

    std::vector<vec2> points = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
    points.push_back({0, 1});
    Delaunay delaunay = Delaunay(points);
    bool result = delaunay.Incremental();
    CHECK(result);
    result = CheckEdgesNotIntersecting(delaunay, 100, "InsertPointOnEdge.jpg");
    CHECK(result);
}
TEST(DelaunayTestGroup, PointsInALine) {

    std::vector<vec2> points = {{0, -1}, {-2, 0}, {-1, 0}, {0, 0}, {1, 0}, {2, 0}};
    Delaunay delaunay = Delaunay(points);
    bool result = delaunay.Incremental();
    CHECK(result);
    result = CheckEdgesNotIntersecting(delaunay, 100, "PointsInALine.jpg");
    CHECK(result);
}

#define TRIANGULATE_RANDOM_POINTS_BODY(point_count, bounds, scale)           \
    {                                                                        \
        const int pointCount = point_count;                                  \
        const float minBound = -bounds;                                      \
        const float maxBound = bounds;                                       \
        SetRandomSeed(pointCount);                                           \
        std::vector<vec2> points;                                            \
        points.resize(pointCount);                                           \
        for (int i = 0; i < points.size(); ++i)                              \
            points[i] = vec2{GetRandomValue(minBound, maxBound),             \
                             GetRandomValue(minBound, maxBound)};            \
        Delaunay delaunay = Delaunay(points);                                \
        bool result = delaunay.Incremental();                                \
        CHECK(result);                                                       \
        result = CheckEdgesNotIntersecting(                                  \
            delaunay, scale, "TriangulateRandomPoints" #point_count ".jpg"); \
        CHECK(result);                                                       \
    }

#if MAX_POINTS_TEST >= 10
TEST(DelaunayTestGroup, TriangulateRandomPoints10)
#else
IGNORE_TEST(DelaunayTestGroup, TriangulateRandomPoints10)
#endif
TRIANGULATE_RANDOM_POINTS_BODY(10, 100, 5)

#if MAX_POINTS_TEST >= 100
TEST(DelaunayTestGroup, TriangulateRandomPoints100)
#else
IGNORE_TEST(DelaunayTestGroup, TriangulateRandomPoints100)
#endif
TRIANGULATE_RANDOM_POINTS_BODY(100, 100, 5)

#if MAX_POINTS_TEST >= 1000
TEST(DelaunayTestGroup, TriangulateRandomPoints1000)
#else
IGNORE_TEST(DelaunayTestGroup, TriangulateRandomPoints1000)
#endif
TRIANGULATE_RANDOM_POINTS_BODY(1000, 100, 5)

#if MAX_POINTS_TEST >= 10000
TEST(DelaunayTestGroup, TriangulateRandomPoints10000)
#else
IGNORE_TEST(DelaunayTestGroup, TriangulateRandomPoints10000)
#endif
TRIANGULATE_RANDOM_POINTS_BODY(10000, 100, 5)

#define TRIANGULARE_SPHERICAL_RANDOM_POINTS_BODY(point_count)                      \
    {                                                                              \
        const int pointCount = point_count;                                        \
        const float radius = 100;                                                  \
        std::vector<vec3> points;                                                  \
        Json::Value json = JsonUtility::FromFile(                                  \
            RESOURCES_PATH "planet_data/" #point_count                             \
                           "_tiles/points_" #point_count ".json");                 \
        if (!json.isNull())                                                        \
            JsonUtility::FromJson(json, points);                                  \
        else {                                                                     \
            SetRandomSeed(pointCount);                                             \
            points.resize(pointCount);                                             \
            for (int i = 0; i < points.size(); ++i) {                              \
                vec3 v =                                                           \
                    vec3{GetRandomValue(-1.0f, 1.0f), GetRandomValue(-1.0f, 1.0f), \
                         GetRandomValue(-1.0f, 1.0f)};                             \
                points[i] = glm::normalize(v) * radius;                            \
            }                                                                      \
        }                                                                          \
        SphericalDelaunay delaunay = SphericalDelaunay(points);                    \
        bool result = delaunay.Incremental();                                      \
        CHECK(result);                                                             \
    }

#if MAX_POINTS_TEST >= 10
TEST(DelaunayTestGroup, TriangulateSphericalRandomPoints10)
#else
IGNORE_TEST(DelaunayTestGroup, TriangulateSphericalRandomPoints10)
#endif
TRIANGULARE_SPHERICAL_RANDOM_POINTS_BODY(10)

#if MAX_POINTS_TEST >= 100
TEST(DelaunayTestGroup, TriangulateSphericalRandomPoints100)
#else
IGNORE_TEST(DelaunayTestGroup, TriangulateSphericalRandomPoints100)
#endif
TRIANGULARE_SPHERICAL_RANDOM_POINTS_BODY(100)

#if MAX_POINTS_TEST >= 1000
TEST(DelaunayTestGroup, TriangulateSphericalRandomPoints1000)
#else
IGNORE_TEST(DelaunayTestGroup, TriangulateSphericalRandomPoints1000)
#endif
TRIANGULARE_SPHERICAL_RANDOM_POINTS_BODY(1000)

#if MAX_POINTS_TEST >= 10000
TEST(DelaunayTestGroup, TriangulateSphericalRandomPoints10000)
#else
IGNORE_TEST(DelaunayTestGroup, TriangulateSphericalRandomPoints10000)
#endif
TRIANGULARE_SPHERICAL_RANDOM_POINTS_BODY(10000)

#pragma endregion

#endif
