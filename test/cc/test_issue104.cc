#include <cmath>
#include <memory>
#include <vector>

#include "gtest/gtest.h"
#include "src/cc/bidirectional.h"

namespace bidirectional {

/**
 * The pruning when joining the forward and backward labels has to take into
 * account the weight of the edge between them, which can be negative.
 */
class TestIssue104 : public ::testing::Test {
 protected:
  // 0: Source, 1-4: N0-N3, 5: Sink
  const int                      number_vertices = 6;
  const int                      number_edges    = 13;
  const int                      source_id       = 0;
  const int                      sink_id         = 5;
  const std::vector<double>      max_res         = {8.0};
  const std::vector<double>      min_res         = {0.0};
  std::unique_ptr<BiDirectional> bidirectional;
  const std::vector<int>         final_path = {0, 3, 1, 2, 4, 5};
  const std::vector<double>      final_res  = {8.0};
  const double                   final_cost = -2.21;

  void SetUp() override {
    bidirectional = std::make_unique<BiDirectional>(
        number_vertices, number_edges, source_id, sink_id, max_res, min_res);

    bidirectional->addNodes({0, 1, 2, 3, 4, 5});

    bidirectional->addEdge(0, 2, 3.83, {3});
    bidirectional->addEdge(0, 3, 3.53, {1});
    bidirectional->addEdge(0, 1, 2.55, {1});
    bidirectional->addEdge(1, 3, 0.5, {1});
    bidirectional->addEdge(1, 2, -1.54, {1});
    bidirectional->addEdge(2, 4, -5.48, {2});
    bidirectional->addEdge(2, 3, 0.57, {1});
    bidirectional->addEdge(3, 1, -2.81, {3});
    bidirectional->addEdge(3, 2, 4.48, {3});
    bidirectional->addEdge(3, 4, 4.11, {1});
    bidirectional->addEdge(4, 1, 4.93, {2});
    bidirectional->addEdge(4, 2, -1.79, {2});
    bidirectional->addEdge(4, 5, 4.09, {1});

    bidirectional->setElementary(true);
  }

  void checkPath() {
    ASSERT_EQ(bidirectional->getPath(), final_path);
    ASSERT_EQ(bidirectional->getConsumedResources(), final_res);
    ASSERT_NEAR(bidirectional->getTotalCost(), final_cost, 1e-9);
  }
};

TEST_F(TestIssue104, testBoth) {
  bidirectional->run();
  checkPath();
}

TEST_F(TestIssue104, testForward) {
  bidirectional->setDirection("forward");
  bidirectional->run();
  checkPath();
}

/**
 * Edges that do not consume the critical resource (e.g. into the Sink) must
 * not be counted as consuming one unit by the backward search.
 */
class TestIssue104ZeroResource : public ::testing::Test {
 protected:
  const int                      number_vertices = 4;
  const int                      number_edges    = 4;
  const int                      source_id       = 0;
  const int                      sink_id         = 3;
  const std::vector<double>      max_res         = {20.0};
  const std::vector<double>      min_res         = {0.0};
  std::unique_ptr<BiDirectional> bidirectional;
  const std::vector<int>         final_path = {0, 1, 2, 3};
  const std::vector<double>      final_res  = {20.0};
  const double                   final_cost = -11.0;

  void SetUp() override {
    bidirectional = std::make_unique<BiDirectional>(
        number_vertices, number_edges, source_id, sink_id, max_res, min_res);

    bidirectional->addNodes({0, 1, 2, 3});

    bidirectional->addEdge(0, 1, -5.0, {10});
    bidirectional->addEdge(1, 2, -5.0, {10});
    bidirectional->addEdge(2, 3, -1.0, {0});
    bidirectional->addEdge(0, 3, 0.0, {10});
  }

  void checkPath() {
    ASSERT_EQ(bidirectional->getPath(), final_path);
    ASSERT_EQ(bidirectional->getConsumedResources(), final_res);
    ASSERT_EQ(bidirectional->getTotalCost(), final_cost);
  }
};

TEST_F(TestIssue104ZeroResource, testBoth) {
  bidirectional->run();
  checkPath();
}

TEST_F(TestIssue104ZeroResource, testForward) {
  bidirectional->setDirection("forward");
  bidirectional->run();
  checkPath();
}

TEST_F(TestIssue104ZeroResource, testBackward) {
  bidirectional->setDirection("backward");
  bidirectional->run();
  checkPath();
}

TEST_F(TestIssue104ZeroResource, testBothElementary) {
  bidirectional->setElementary(true);
  bidirectional->run();
  checkPath();
}

} // namespace bidirectional
