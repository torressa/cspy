#include <memory>
#include <vector>

#include "gtest/gtest.h"
#include "src/cc/bidirectional.h"

namespace bidirectional {

/// Threshold with the bidirectional algorithm
class TestIssue91 : public ::testing::Test {
 protected:
  // 0: Source, 1-7: A, 8: Sink, 9-16: B
  const int                      number_vertices = 17;
  const int                      number_edges    = 17;
  const int                      source_id       = 0;
  const int                      sink_id         = 8;
  const std::vector<double>      max_res         = {10.0};
  const std::vector<double>      min_res         = {0.0};
  std::unique_ptr<BiDirectional> bidirectional;
  const std::vector<int> optimal_path = {0, 9, 10, 11, 12, 13, 14, 15, 16, 8};
  const double           optimal_cost = -10.0;

  void SetUp() override {
    // Path with cost 6
    const std::vector<int>    a       = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    const std::vector<double> a_costs = {1, 1, 1, 1, 0.5, 0.5, 0.5, 0.5};
    // Path with cost -10
    const std::vector<int>    b       = {0, 9, 10, 11, 12, 13, 14, 15, 16, 8};
    const std::vector<double> b_costs = {
        -2, -2, -2, -1, -1, -1, -0.5, -0.25, -0.25};

    bidirectional = std::make_unique<BiDirectional>(
        number_vertices, number_edges, source_id, sink_id, max_res, min_res);

    bidirectional->addNodes(
        {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16});

    for (int i = 0; i < a_costs.size(); ++i)
      bidirectional->addEdge(a[i], a[i + 1], a_costs[i], {1});
    for (int i = 0; i < b_costs.size(); ++i)
      bidirectional->addEdge(b[i], b[i + 1], b_costs[i], {1});
  }

  void checkValid(const double& threshold) {
    ASSERT_EQ(bidirectional->getPath().front(), source_id);
    ASSERT_EQ(bidirectional->getPath().back(), sink_id);
    ASSERT_LE(bidirectional->getTotalCost(), threshold);
    ASSERT_LE(bidirectional->getConsumedResources()[0], max_res[0]);
  }
};

TEST_F(TestIssue91, testBothThresholdReached) {
  bidirectional->setThreshold(6.0);
  bidirectional->run();
  checkValid(6.0);
}

TEST_F(TestIssue91, testForwardThresholdReached) {
  bidirectional->setDirection("forward");
  bidirectional->setThreshold(6.0);
  bidirectional->run();
  checkValid(6.0);
}

TEST_F(TestIssue91, testBothThresholdNotReached) {
  bidirectional->setThreshold(-20.0);
  bidirectional->run();
  ASSERT_EQ(bidirectional->getPath(), optimal_path);
  ASSERT_EQ(bidirectional->getTotalCost(), optimal_cost);
}

TEST_F(TestIssue91, testBothElementaryThresholdReached) {
  bidirectional->setElementary(true);
  bidirectional->setThreshold(-5.0);
  bidirectional->run();
  checkValid(-5.0);
}

} // namespace bidirectional
