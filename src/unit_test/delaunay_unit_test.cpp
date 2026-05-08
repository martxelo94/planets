#if !NDEBUG

#include "../generator/delaunay.hpp"
#include "../generator/spherical_delaunay.hpp"
#include "../utility/geometry.h"
#include "../utility/random.hpp"
#include <CppUTest/TestHarness.h>
#include <algorithm>
#include <iostream>
#include <raylib.h>
#include <vector>

#pragma region UTILITY
#define TAKE_SCREENSHOT

#ifdef TAKE_SCREENSHOT
void StartWindow(Vector2 windowSize) {
  SetTraceLogLevel(LOG_NONE);
  InitWindow(windowSize.x, windowSize.y, "Screenshot");
  SetTargetFPS(60);
  SetTraceLogLevel(LOG_ALL);
}
void EndWindow() {
  SetTraceLogLevel(LOG_NONE);
  CloseWindow();
  SetTraceLogLevel(LOG_ALL);
}
void DrawLines(const std::vector<Delaunay::AdjacencyMapKeyType> &edges,
               const std::vector<Vector2> &points, float scale,
               Vector2 windowSize, Color color) {
  for (int i = 0; i < edges.size(); ++i) {
    Delaunay::IndexType i0, i1;
    Delaunay::SplitLong(edges[i], &i0, &i1);
    Vector2 p0 = points[i0] * scale;
    p0.x += windowSize.x * 0.5f;
    p0.y = windowSize.y * 0.5f -p0.y;
    Vector2 p1 = points[i1] * scale;
    p1.x += windowSize.x * 0.5f;
    p1.y = windowSize.y * 0.5f - p1.y;
    DrawLine(p0.x, p0.y, p1.x, p1.y, color);
    Vector2 mid = Vector2Lerp(p0, p1, 0.5f);
    DrawText(TextFormat("(%i,%i)", i0, i1), mid.x, mid.y, 10, DARKBLUE);
  }
  for (int i = 0; i < points.size(); ++i) {
    Vector2 p0 = points[i] * scale;
    p0.x += windowSize.x * 0.5f;
    p0.y = windowSize.y * 0.5f - p0.y;
    DrawCircle(p0.x, p0.y, 5, BLUE);
    DrawText(TextFormat("%i", i), p0.x, p0.y, 10, color);
  }
}
#endif
bool CheckEdgesNotIntersecting(const Delaunay &delaunay, float scale,
                               const char *screenshotName) {
  const Delaunay::Data &data = delaunay.GetData();
  std::vector<Delaunay::AdjacencyMapKeyType> edges;
  edges.reserve(data.edges.size() * 3); // mas o menos este size
  for (int i = 0; i < data.edges.size(); ++i) {
    Delaunay::IndexType i0 = i;
    for (int j = 0; j < data.edges[i].size(); ++j) {
      Delaunay::IndexType i1 = data.edges[i][j];
      Delaunay::AdjacencyMapKeyType i0i1 = Delaunay::AdjacencyKey(i0, i1);
      Delaunay::AdjacencyMapKeyType i1i0 = Delaunay::AdjacencyKey(i1, i0);
      if (std::find(edges.cbegin(), edges.cend(), i0i1) != edges.cend())
        continue;
      if (std::find(edges.cbegin(), edges.cend(), i1i0) != edges.cend())
        continue;
      edges.push_back(i0i1);
    }
  }
  std::vector<Delaunay::AdjacencyMapKeyType> intersectingEdges;
  std::vector<
      std::pair<Delaunay::AdjacencyMapKeyType, Delaunay::AdjacencyMapKeyType>>
      intersectingEdgePairs;
  const std::vector<Vector2> &points = delaunay.GetPoints();
  // comprobar intersecciones
  for (int i = 0; i < edges.size() - 1; ++i) {
    for (int j = i + 1; j < edges.size(); ++j) {
      Delaunay::IndexType i0, i1, i2, i3;
      Delaunay::SplitLong(edges[i], &i0, &i1);
      Delaunay::SplitLong(edges[j], &i2, &i3);
      if (i0 == i2)
        continue;
      if (i0 == i3)
        continue;
      if (i1 == i2)
        continue;
      if (i1 == i3)
        continue;
      LineSegment l0 = {points[i0], points[i1]};
      LineSegment l1 = {points[i2], points[i3]};
      Vector2 intersection;
      bool result = LineSegmentIntersection(l0, l1, &intersection);
      if (result) {
        bool added = false;
        if (std::find(intersectingEdges.cbegin(), intersectingEdges.cend(),
                      edges[i]) == intersectingEdges.cend())
          intersectingEdges.push_back(edges[i]);
        else
          added = true;
        if (std::find(intersectingEdges.cbegin(), intersectingEdges.cend(),
                      edges[j]) == intersectingEdges.cend())
          intersectingEdges.push_back(edges[j]);
        else
          added = true;
        if (!added)
          intersectingEdgePairs.push_back({edges[i], edges[j]});
      }
    }
  }
#ifdef TAKE_SCREENSHOT
  // TAKE SCREENSHOT
  {
    const Vector2 windowSize = {1080, 1080};
    StartWindow(windowSize);
    while (!WindowShouldClose()) {
      // if (IsKeyPressed(KEY_S)){
      //   break;
      // }
      BeginDrawing();
      ClearBackground(RAYWHITE);
      DrawLines(edges, delaunay.GetPoints(), scale, windowSize, BLACK);
      DrawLines(intersectingEdges, delaunay.GetPoints(), scale, windowSize,
                RED);
      // DrawText("Press key 's' to take a screenshot..", 200, 200, 20, GRAY);
      EndDrawing();
    }
    TakeScreenshot(screenshotName);
    EndWindow();
  }
#endif
  if (!intersectingEdges.empty()) {
    TraceLog(LOG_ERROR,
             "Delaunay triangulation wrong for %i points:", points.size());
    for (int i = 0; i < intersectingEdgePairs.size(); ++i) {
      Delaunay::IndexType i0, i1, i2, i3;
      Delaunay::SplitLong(intersectingEdgePairs[i].first, &i0, &i1);
      Delaunay::SplitLong(intersectingEdgePairs[i].second, &i2, &i3);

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
  std::vector<Vector2> points = {{0, 0}, {1, 1}};
  Delaunay delaunay = Delaunay(points);
  // must fail
  bool result = delaunay.Incremental();
  CHECK(!result);
}
TEST(DelaunayTestGroup, FailDegenerateTriangle) {
  std::vector<Vector2> points = {{-1, 0}, {0, 0}, {1, 0}};
  Delaunay delaunay = Delaunay(points);
  // must fail
  bool result = delaunay.Incremental();
  CHECK(!result);
}

TEST(DelaunayTestGroup, TriangulateOneTriangle) {
  std::vector<Vector2> points = {{-1, 0}, {1, 0}, {0, sqrt(4.0f - 1)}};
  Delaunay delaunay = Delaunay(points);
  bool result = delaunay.Incremental();
  CHECK(result);
  result =
      CheckEdgesNotIntersecting(delaunay, 100, "TriangulateOneTriangle.jpg");
  CHECK(result);
}

TEST(DelaunayTestGroup, TriangulateSquare) {
  std::vector<Vector2> points = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
  Delaunay delaunay = Delaunay(points);
  bool result = delaunay.Incremental();
  CHECK(result);
  result = CheckEdgesNotIntersecting(delaunay, 100, "TriangulateSquare.jpg");
  CHECK(result);
}

TEST(DelaunayTestGroup, InsertPointOnEdge) {

  std::vector<Vector2> points = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
  points.push_back({0, 1});
  Delaunay delaunay = Delaunay(points);
  bool result = delaunay.Incremental();
  CHECK(result);
  result = CheckEdgesNotIntersecting(delaunay, 100, "InsertPointOnEdge.jpg");
  CHECK(result);
}
TEST(DelaunayTestGroup, PointsInALine) {

  std::vector<Vector2> points = {{0, -1}, {-2, 0}, {-1, 0},
                                 {0, 0},  {1, 0},  {2, 0}};
  Delaunay delaunay = Delaunay(points);
  bool result = delaunay.Incremental();
  CHECK(result);
  result = CheckEdgesNotIntersecting(delaunay, 100, "PointsInALine.jpg");
  CHECK(result);
}

TEST(DelaunayTestGroup, TriangulateRandomPoints10) {
  const int pointCount = 10;
  const float minBound = -100;
  const float maxBound = 100;
  SetRandomSeed(pointCount);
  std::vector<Vector2> points;
  points.resize(pointCount);
  for (int i = 0; i < points.size(); ++i)
    points[i] = Vector2{GetRandomValue(minBound, maxBound),
                        GetRandomValue(minBound, maxBound)};
  Delaunay delaunay = Delaunay(points);
  bool result = delaunay.Incremental();
  CHECK(result);
  result =
      CheckEdgesNotIntersecting(delaunay, 5, "TriangulateRandomPoints10.jpg");
  CHECK(result);
}
TEST(DelaunayTestGroup, TriangulateRandomPoints100) {
  const int pointCount = 100;
  const float minBound = -100;
  const float maxBound = 100;
  SetRandomSeed(pointCount);
  std::vector<Vector2> points;
  points.resize(pointCount);
  for (int i = 0; i < points.size(); ++i)
    points[i] = Vector2{GetRandomValue(minBound, maxBound),
                        GetRandomValue(minBound, maxBound)};
  Delaunay delaunay = Delaunay(points);
  bool result = delaunay.Incremental();
  CHECK(result);
  result =
      CheckEdgesNotIntersecting(delaunay, 5, "TriangulateRandomPoints100.jpg");
  CHECK(result);
}

TEST(DelaunayTestGroup, TriangulateRandomPoints1000) {}

TEST(DelaunayTestGroup, TriangulateRandomPoints10000) {}

TEST(DelaunayTestGroup, TriangulateSphericalRandomPoints10) {}
TEST(DelaunayTestGroup, TriangulateSphericalRandomPoints1000) {}
TEST(DelaunayTestGroup, TriangulateSphericalRandomPoints10000) {}

#pragma endregion

#endif
