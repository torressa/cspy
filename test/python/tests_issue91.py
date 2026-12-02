# Imports
from cspy import BiDirectional
from networkx import DiGraph

from utils import TestingBase


class TestsIssue91(TestingBase):
    """
    Tests for issue #91
    https://github.com/torressa/cspy/issues/91
    Threshold with the bidirectional algorithm.
    """

    def setUp(self):
        self.max_res, self.min_res = [10], [0]
        self.G = DiGraph(directed=True, n_res=1)
        # Path with cost 6
        a = ["Source"] + ["A" + str(i) for i in range(1, 8)] + ["Sink"]
        for u, v, w in zip(a, a[1:], [1, 1, 1, 1, 0.5, 0.5, 0.5, 0.5]):
            self.G.add_edge(u, v, res_cost=[1], weight=w)
        # Path with cost -10
        b = ["Source"] + ["B" + str(i) for i in range(1, 9)] + ["Sink"]
        for u, v, w in zip(b, b[1:], [-2, -2, -2, -1, -1, -1, -0.5, -0.25, -0.25]):
            self.G.add_edge(u, v, res_cost=[1], weight=w)

        self.optimal_path = b
        self.optimal_cost = -10.0

    def check_valid(self, alg, threshold):
        self.assertEqual(alg.path[0], "Source")
        self.assertEqual(alg.path[-1], "Sink")
        self.assertLessEqual(alg.total_cost, threshold)
        self.assertLessEqual(alg.consumed_resources[0], self.max_res[0])

    def test_both_threshold_reached(self):
        alg = BiDirectional(self.G, self.max_res, self.min_res, threshold=6)
        alg.run()
        self.check_valid(alg, 6)

    def test_forward_threshold_reached(self):
        alg = BiDirectional(
            self.G, self.max_res, self.min_res, direction="forward", threshold=6
        )
        alg.run()
        self.check_valid(alg, 6)

    def test_both_threshold_not_reached(self):
        alg = BiDirectional(self.G, self.max_res, self.min_res, threshold=-20)
        alg.run()
        self.assertEqual(alg.path, self.optimal_path)
        self.assertEqual(alg.total_cost, self.optimal_cost)

    def test_both_elementary_threshold_reached(self):
        alg = BiDirectional(
            self.G, self.max_res, self.min_res, elementary=True, threshold=-5
        )
        alg.run()
        self.check_valid(alg, -5)
