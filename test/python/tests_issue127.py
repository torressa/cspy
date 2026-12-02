# Imports
from cspy import GRASP, GreedyElim, PSOLGENT, Tabu
from networkx import DiGraph
from numpy import array

from utils import TestingBase


class TestsIssue127(TestingBase):
    """
    Tests for issue #127
    https://github.com/torressa/cspy/issues/127
    The minimum resources must only be checked for the whole path.
    """

    def setUp(self):
        self.max_res, self.min_res = [5], [2]
        self.G = DiGraph(directed=True, n_res=1)
        self.G.add_edge("Source", "A", res_cost=array([1]), weight=1)
        self.G.add_edge("A", "Sink", res_cost=array([1]), weight=1)

        self.result_path = ["Source", "A", "Sink"]
        self.total_cost = 2
        self.consumed_resources = [2]

    def test_greedyelim(self):
        alg = GreedyElim(self.G, self.max_res, self.min_res)
        alg.run()
        self.check_result(
            alg, self.result_path, self.total_cost, self.consumed_resources
        )

    def test_tabu(self):
        alg = Tabu(self.G, self.max_res, self.min_res)
        alg.run()
        self.check_result(
            alg, self.result_path, self.total_cost, self.consumed_resources
        )

    def test_grasp(self):
        alg = GRASP(self.G, self.max_res, self.min_res)
        alg.run()
        self.check_result(
            alg, self.result_path, self.total_cost, self.consumed_resources
        )

    def test_psolgent(self):
        alg = PSOLGENT(self.G, self.max_res, self.min_res, seed=1)
        alg.run()
        self.check_result(
            alg, self.result_path, self.total_cost, self.consumed_resources
        )
