#if !NDEBUG

#include <raylib.h>
#include "../generator/delaunay.hpp"
#include "../generator/spherical_delaunay.hpp"
#include "../utility/random.hpp"
#include <CppUTest/TestHarness.h>
#include <vector>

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
}

TEST(DelaunayTestGroup, TriangulateSquare) {
  std::vector<Vector2> points = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
  Delaunay delaunay = Delaunay(points);
  bool result = delaunay.Incremental();
  CHECK(result);
}

TEST(DelaunayTestGroup, InsertPointOnEdge) {

  std::vector<Vector2> points = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
  points.push_back({0, 1});
  Delaunay delaunay = Delaunay(points);
  bool result = delaunay.Incremental();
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
}

TEST(DelaunayTestGroup, TriangulateRandomPoints1000) {}

TEST(DelaunayTestGroup, TriangulateRandomPoints10000) {}

TEST(DelaunayTestGroup, TriangulateSphericalRandomPoints10) {}
TEST(DelaunayTestGroup, TriangulateSphericalRandomPoints1000) {}
TEST(DelaunayTestGroup, TriangulateSphericalRandomPoints10000) {}
#endif