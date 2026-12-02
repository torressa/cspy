#include <memory>
#include <vector>

#include "gtest/gtest.h"
#include "src/cc/bidirectional.h"
#include "test/cc/utils.h"

namespace bidirectional {

class TestIssue114 : public ::testing::Test {
 protected:
  const int                      number_vertices = 5;
  const int                      number_edges    = 6;
  const int                      source_id       = 0;
  const int                      sink_id         = 4;
  const std::vector<double>      max_res         = {4.0, 20.0};
  const std::vector<double>      min_res         = {2.0, 0.0};
  std::unique_ptr<BiDirectional> bidirectional;
  const std::vector<int>         final_path = {0, 1, 2, 3, 4};
  const std::vector<double>      final_res  = {4.0, 18.0};
  const double                   final_cost = -10.0;

  void SetUp() override {
    bidirectional = std::make_unique<BiDirectional>(
        number_vertices, number_edges, source_id, sink_id, max_res, min_res);

    bidirectional->addNodes({0, 1, 2, 3, 4});

    bidirectional->addEdge(0, 1, 0.0, {1, 2});
    bidirectional->addEdge(1, 2, 0.0, {1, 3});
    bidirectional->addEdge(1, 3, 0.0, {1, 1});
    bidirectional->addEdge(2, 3, -10.0, {1, 3});
    bidirectional->addEdge(2, 4, 10.0, {1, 2});
    bidirectional->addEdge(3, 4, 0.0, {1, 10});
  }
};

TEST_F(TestIssue114, testBoth) {
  bidirectional->run();
  checkResult(*bidirectional, final_path, final_res, final_cost);
}

TEST_F(TestIssue114, testForward) {
  bidirectional->setDirection("forward");
  bidirectional->run();
  checkResult(*bidirectional, final_path, final_res, final_cost);
}

TEST_F(TestIssue114, testBackward) {
  bidirectional->setDirection("backward");
  bidirectional->run();
  checkResult(*bidirectional, final_path, final_res, final_cost);
}

/**
 * Labels that have not reached a positive minimum resource must not dominate
 * labels that still can.
 */
class TestIssue114Dominance : public ::testing::Test {
 protected:
  const int                      number_vertices = 4;
  const int                      number_edges    = 5;
  const int                      source_id       = 0;
  const int                      sink_id         = 3;
  const std::vector<double>      max_res         = {5.0, 4.0};
  const std::vector<double>      min_res         = {0.0, 2.0};
  std::unique_ptr<BiDirectional> bidirectional;
  const std::vector<int>         final_path = {0, 1, 2, 3};
  const std::vector<double>      final_res  = {5.0, 4.0};
  const double                   final_cost = 4.0;

  void SetUp() override {
    bidirectional = std::make_unique<BiDirectional>(
        number_vertices, number_edges, source_id, sink_id, max_res, min_res);

    bidirectional->addNodes({0, 1, 2, 3});

    bidirectional->addEdge(0, 1, 1.0, {1, 2});
    bidirectional->addEdge(0, 3, 3.0, {3, 1});
    bidirectional->addEdge(1, 2, -2.0, {3, 1});
    bidirectional->addEdge(1, 3, 5.0, {2, 1});
    bidirectional->addEdge(2, 3, 5.0, {1, 1});
  }
};

TEST_F(TestIssue114Dominance, testBoth) {
  bidirectional->run();
  checkResult(*bidirectional, final_path, final_res, final_cost);
}

TEST_F(TestIssue114Dominance, testForward) {
  bidirectional->setDirection("forward");
  bidirectional->run();
  checkResult(*bidirectional, final_path, final_res, final_cost);
}

TEST_F(TestIssue114Dominance, testBackward) {
  bidirectional->setDirection("backward");
  bidirectional->run();
  checkResult(*bidirectional, final_path, final_res, final_cost);
}

/**
 * The forward search reaches the sink only through an edge that violates a
 * minimum resource, so no best label is stored for the sink when merging.
 */
class TestIssue114Sink : public ::testing::Test {
 protected:
  const int                      number_vertices = 4;
  const int                      number_edges    = 4;
  const int                      source_id       = 0;
  const int                      sink_id         = 3;
  const std::vector<double>      max_res         = {5.0, 13.0};
  const std::vector<double>      min_res         = {0.0, 4.0};
  std::unique_ptr<BiDirectional> bidirectional;
  const std::vector<int>         final_path = {0, 1, 2, 3};
  const std::vector<double>      final_res  = {3.0, 6.0};
  const double                   final_cost = 3.0;

  void SetUp() override {
    bidirectional = std::make_unique<BiDirectional>(
        number_vertices, number_edges, source_id, sink_id, max_res, min_res);

    bidirectional->addNodes({0, 1, 2, 3});

    bidirectional->addEdge(0, 1, 1.0, {1, 2});
    bidirectional->addEdge(1, 2, 1.0, {1, 2});
    bidirectional->addEdge(2, 3, 1.0, {1, 2});
    bidirectional->addEdge(0, 3, -5.0, {2, 1});
  }
};

TEST_F(TestIssue114Sink, testBoth) {
  bidirectional->run();
  checkResult(*bidirectional, final_path, final_res, final_cost);
}

} // namespace bidirectional
