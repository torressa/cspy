#include <cmath>      // abs
#include <ctime>      // clock
#include <filesystem> // temp_directory_path, current_path
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// gtest
#include "gtest/gtest.h"
// PathWyse (https://github.com/pathwyse/pathwyse, GPLv3, fetched by CMake)
#include "solver.h"
// cspy
#include "test/cc/utils.h" // loadMaxMinRes, skipLines, writeToFile, getElapsedTime, getBestCost

namespace pathwyse_benchmarks {

/**
 * Writes a Beasley and Christofides instance in the PathWyse format.
 *
 * - Nodes 1..n are renamed 0..n-1, origin = 0, destination = n-1.
 * - As in the cspy and boost benchmarks, arcs entering the source or leaving
 *   the sink are dropped.
 * - The resources are arc based (lower bounds are all 0), so they are modelled
 *   with PathWyse's TIME resource (arc consumption, upper bound only).
 * - Costs and consumptions are integers.
 */
void writePathwyseInstance(
    const std::string&         path_to_instance,
    const std::string&         path_to_output,
    const int&                 num_nodes,
    const int&                 num_arcs,
    const int&                 num_resources,
    const std::vector<double>& max_res) {
  std::ifstream      instance_file(path_to_instance);
  std::istringstream iss;
  std::string        line;
  skipLines(instance_file, line, 3);
  skipLines(instance_file, line, num_nodes);

  std::ostringstream edge_cost, edge_consumption;
  for (int i = 0; i < num_arcs; ++i) {
    std::getline(instance_file, line);
    iss.clear();
    iss.str(line);
    int    tail, head;
    double weight;
    iss >> tail >> head >> weight;
    std::vector<int> res_cost(num_resources, 0);
    for (int j = 0; j < num_resources; ++j) {
      double r;
      iss >> r;
      res_cost[j] = static_cast<int>(r);
    }
    if (head == 1 || tail == num_nodes) {
      continue;
    }
    edge_cost << tail - 1 << " " << head - 1 << " " << static_cast<int>(weight)
              << "\n";
    for (int j = 0; j < num_resources; ++j) {
      edge_consumption << j << " " << tail - 1 << " " << head - 1 << " "
                       << res_cost[j] << "\n";
    }
  }

  std::ofstream out(path_to_output);
  out << "NAME : beasley\nSIZE : " << num_nodes << "\nDIRECTED : 1\n"
      << "CYCLIC : 1\nORIGIN : 0\nDESTINATION : " << num_nodes - 1 << "\n"
      << "RESOURCES : " << num_resources << "\nRES_NAMES :";
  for (int j = 0; j < num_resources; ++j)
    out << " " << j;
  out << "\nRES_TYPE\n";
  for (int j = 0; j < num_resources; ++j)
    out << j << " TIME\n";
  out << "END\nRES_BOUND\n";
  for (int j = 0; j < num_resources; ++j)
    out << j << " 0 " << static_cast<int>(max_res[j]) << "\n";
  out << "END\nEDGE_COST\n"
      << edge_cost.str() << "END\nEDGE_CONSUMPTION\n"
      << edge_consumption.str()
      << "END\nNODE_COST\nEND\nNODE_CONSUMPTION\nEND\n";
}

/**
 * TestBenchmarksPathwyse fixture class for unittests. Inherits from gtest.
 */
class TestBenchmarksPathwyse : public ::testing::TestWithParam<int> {
 public:
  int               instance_number;
  const int         number_repetitions = 100;
  const std::string path_to_data =
      "/root/benchmarks/beasley_christofides_1989/";
  const std::string output_path = "/root/build/";

  void SetUp() override { instance_number = GetParam(); }

  // PathWyse reads its settings from "pathwyse.set" in the working directory,
  // so run from a temporary directory with our own settings. Everything else
  // is left to the PathWyse defaults.
  static void SetUpTestSuite() {
    work_dir = std::filesystem::temp_directory_path() / "cspy_pathwyse_bench";
    std::filesystem::create_directories(work_dir);
    std::ofstream set(work_dir / "pathwyse.set");
    // Costs are integers: do not rescale them
    // Single thread: clock() (CPU time) is comparable with cspy and boost
    set << "verbosity = 0\n"
        << "problem/decimal_digits = 0\n"
        << "algo_parallel = 0\n"
        << "algo/default/parallel = 0\n";
    set.close();
    previous_dir = std::filesystem::current_path();
    std::filesystem::current_path(work_dir);
  }
  static void TearDownTestSuite() {
    std::filesystem::current_path(previous_dir);
  }

  static std::filesystem::path work_dir;
  static std::filesystem::path previous_dir;
};

std::filesystem::path TestBenchmarksPathwyse::work_dir;
std::filesystem::path TestBenchmarksPathwyse::previous_dir;

/* Instance tests */

TEST_P(TestBenchmarksPathwyse, test_pathwyse) {
  const std::string path_to_instance =
      path_to_data + "rcsp" + std::to_string(instance_number) + ".txt";
  const std::string path_to_pw_instance =
      (work_dir / ("rcsp" + std::to_string(instance_number) + ".sppcc"))
          .string();
  int                 num_nodes, num_arcs, num_resources;
  std::vector<double> max_res, min_res;
  loadMaxMinRes(
      &max_res,
      &min_res,
      &num_nodes,
      &num_arcs,
      &num_resources,
      path_to_instance);
  writePathwyseInstance(
      path_to_instance,
      path_to_pw_instance,
      num_nodes,
      num_arcs,
      num_resources,
      max_res);

  double average_time = 0.0;
  for (int i = 1; i < number_repetitions + 1; ++i) {
    Solver pathwyse;
    // Reading the problem is not timed (like loading the graph in the cspy and
    // boost benchmarks). Algorithm setup (incl. preprocessing) and solve are.
    pathwyse.readProblem(path_to_pw_instance);

    clock_t start = clock();
    pathwyse.setupAlgorithms();
    pathwyse.solve();
    average_time += (getElapsedTime(start) - average_time) / i;

    const bool feasible = pathwyse.getNumberOfSolutions() > 0 &&
                          pathwyse.getSolutionStatus(0) != PATH_INFEASIBLE;
    if (instance_number == 14) {
      ASSERT_FALSE(feasible);
    } else {
      ASSERT_TRUE(feasible);
      ASSERT_EQ(
          std::round(pathwyse.getSolutionObjective(0)),
          getBestCost(path_to_data, instance_number));
    }
  }
  writeToFile(
      output_path,
      "results_pathwyse.txt",
      std::to_string(instance_number) + " " + std::to_string(average_time));
}

INSTANTIATE_TEST_SUITE_P(
    TestBenchmarksBeasleyPathwyse,
    TestBenchmarksPathwyse,
    ::testing::Range(1, 25));

} // namespace pathwyse_benchmarks
