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

bool CheckEdgesNotIntersecting(const Delaunay &delaunay) {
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
  std::vector<
      std::pair<Delaunay::AdjacencyMapKeyType, Delaunay::AdjacencyMapKeyType>>
      intersectingEdges;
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
        intersectingEdges.push_back({edges[i], edges[j]});
      }
    }
  }
  if (!intersectingEdges.empty()) {
    TraceLog(LOG_ERROR,
             "Delaunay triangulation wrong for %i points:", points.size());
    for (int i = 0; i < intersectingEdges.size(); ++i) {
      Delaunay::IndexType i0, i1, i2, i3;
      Delaunay::SplitLong(intersectingEdges[i].first, &i0, &i1);
      Delaunay::SplitLong(intersectingEdges[i].second, &i2, &i3);

      std::cout << TextFormat("Edge {%i,%i} intersects with {%i,%i}", i0, i1,
                              i2, i3)
                << std::endl;
    }
    return false;
  }
  return true;
}
void ScreenshotDelaunay(const Delaunay &delaunay, const char *screenshotName) {
  SetTraceLogLevel(LOG_NONE);
  const int width = 1080;
  const int height = 1024;
  InitWindow(width, height, screenshotName);
  SetTargetFPS(60);
  SetTraceLogLevel(LOG_ALL);

  std::string screenshotPath = std::string("screenshots/") + screenshotName;
  TakeScreenshot(screenshotPath.c_str());

  BeginDrawing();
  ClearBackground(RAYWHITE);
  {
    const Delaunay::Data &data = delaunay.GetData();
    const std::vector<Vector2> &points = delaunay.GetPoints();
    for (int i = 0; i < data.edges.size(); ++i) {
      const Delaunay::VectorIndexType &edges = data.edges[i];
      Vector2 p0 = points[i];
      p0.x += width * 0.5f;
      p0.y += height * 0.5f;
      for (int j = 0; j < edges.size(); ++j) {
        Vector2 p1 = points[edges[j]];
        p1.x += width * 0.5f;
        p1.y += height * 0.5f;
        DrawLine(p0.x, p0.y, p1.x, p1.y, BLACK);
      }
    }
  }
  EndDrawing();
  SetTraceLogLevel(LOG_NONE);
  CloseWindow();
  SetTraceLogLevel(LOG_ALL);
}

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
  ScreenshotDelaunay(delaunay, "TriangulateOneTriangle.png");
  result = CheckEdgesNotIntersecting(delaunay);
  CHECK(result);
}

TEST(DelaunayTestGroup, TriangulateSquare) {
  std::vector<Vector2> points = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
  Delaunay delaunay = Delaunay(points);
  bool result = delaunay.Incremental();
  CHECK(result);
  ScreenshotDelaunay(delaunay, "TriangulateSquare.png");
  result = CheckEdgesNotIntersecting(delaunay);
  CHECK(result);
}

TEST(DelaunayTestGroup, InsertPointOnEdge) {

  std::vector<Vector2> points = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
  points.push_back({0, 1});
  Delaunay delaunay = Delaunay(points);
  bool result = delaunay.Incremental();
  CHECK(result);
  ScreenshotDelaunay(delaunay, "InsertPointOnEdge.png");
  result = CheckEdgesNotIntersecting(delaunay);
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
  ScreenshotDelaunay(delaunay, "TriangulateRandomPoints10.png");
  result = CheckEdgesNotIntersecting(delaunay);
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
  ScreenshotDelaunay(delaunay, "TriangulateRandomPoints100.png");
  result = CheckEdgesNotIntersecting(delaunay);
  CHECK(result);
}

TEST(DelaunayTestGroup, TriangulateRandomPoints1000) {}

TEST(DelaunayTestGroup, TriangulateRandomPoints10000) {}

TEST(DelaunayTestGroup, TriangulateSphericalRandomPoints10) {}
TEST(DelaunayTestGroup, TriangulateSphericalRandomPoints1000) {}
TEST(DelaunayTestGroup, TriangulateSphericalRandomPoints10000) {}
#endif