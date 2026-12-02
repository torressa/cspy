#include <memory>
#include <stdexcept>
#include <vector>

#include "gtest/gtest.h"
#include "src/cc/bidirectional.h"
#include "test/cc/utils.h"

namespace bidirectional {

class TestIssue103 : public ::testing::Test {
 protected:
  const int                      number_vertices = 4;
  const int                      number_edges    = 7;
  const int                      source_id       = 0;
  const int                      sink_id         = 3;
  const std::vector<double>      max_res         = {3.0};
  const std::vector<double>      min_res         = {0.0};
  std::unique_ptr<BiDirectional> bidirectional;
  // Expected paths, sorted by cost
  const std::vector<std::vector<int>> paths = {{0, 1, 2, 3}, {0, 2, 3}, {0, 3}};
  const std::vector<std::vector<double>> res   = {{3.0}, {2.0}, {1.0}};
  const std::vector<double>              costs = {-5.0, -3.0, 4.0};

  void SetUp() override {
    bidirectional = std::make_unique<BiDirectional>(
        number_vertices, number_edges, source_id, sink_id, max_res, min_res);

    bidirectional->addNodes({0, 1, 2, 3});

    bidirectional->addEdge(0, 1, -3.0, {1});
    bidirectional->addEdge(0, 2, -2.0, {1});
    bidirectional->addEdge(0, 3, 4.0, {1});
    bidirectional->addEdge(1, 3, 1.0, {1});
    bidirectional->addEdge(2, 3, -1.0, {1});
    bidirectional->addEdge(1, 2, -1.0, {1});
    bidirectional->addEdge(2, 1, 2.0, {1});

    bidirectional->setMultiplePaths(true);
  }

  void checkPaths() {
    ASSERT_EQ(bidirectional->getNumberOfPaths(), paths.size());
    for (int k = 0; k < paths.size(); ++k) {
      ASSERT_EQ(bidirectional->getPathk(k), paths[k]);
      ASSERT_EQ(bidirectional->getConsumedResourcesk(k), res[k]);
      ASSERT_EQ(bidirectional->getTotalCostk(k), costs[k]);
    }
    checkResult(*bidirectional, paths[0], res[0], costs[0]);
  }
};

TEST_F(TestIssue103, testForward) {
  bidirectional->setDirection("forward");
  bidirectional->run();
  checkPaths();
}

TEST_F(TestIssue103, testBackward) {
  bidirectional->setDirection("backward");
  bidirectional->run();
  checkPaths();
}

TEST_F(TestIssue103, testNegativeCostPaths) {
  int number_negative = 0;

  bidirectional->setDirection("forward");
  bidirectional->run();
  for (int k = 0; k < bidirectional->getNumberOfPaths(); ++k) {
    if (bidirectional->getTotalCostk(k) < 0)
      ++number_negative;
  }
  ASSERT_EQ(number_negative, 2);
}

TEST_F(TestIssue103, testDefault) {
  bidirectional->setMultiplePaths(false);
  bidirectional->setDirection("forward");
  bidirectional->run();
  ASSERT_EQ(bidirectional->getNumberOfPaths(), 0);
  checkResult(*bidirectional, paths[0], res[0], costs[0]);
}

TEST_F(TestIssue103, testIndexOutOfRange) {
  bidirectional->setDirection("forward");
  bidirectional->run();
  ASSERT_THROW(
      bidirectional->getPathk(bidirectional->getNumberOfPaths()),
      std::out_of_range);
}

} // namespace bidirectional
