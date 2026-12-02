# Imports
from cspy import BiDirectional
from networkx import DiGraph

from utils import TestingBase


class TestsIssue103(TestingBase):
    """
    Tests for issues #103 and #105
    https://github.com/torressa/cspy/issues/103
    https://github.com/torressa/cspy/issues/105
    Returning all the paths found (multiple_paths).
    """

    def setUp(self):
        self.max_res, self.min_res = [3], [0]
        self.G = DiGraph(directed=True, n_res=1)
        self.G.add_edge("Source", "A", res_cost=[1], weight=-3)
        self.G.add_edge("Source", "B", res_cost=[1], weight=-2)
        self.G.add_edge("Source", "Sink", res_cost=[1], weight=4)
        self.G.add_edge("A", "Sink", res_cost=[1], weight=1)
        self.G.add_edge("B", "Sink", res_cost=[1], weight=-1)
        self.G.add_edge("A", "B", res_cost=[1], weight=-1)
        self.G.add_edge("B", "A", res_cost=[1], weight=2)

        self.paths = [
            ["Source", "A", "B", "Sink"],
            ["Source", "B", "Sink"],
            ["Source", "Sink"],
        ]
        self.total_costs = [-5.0, -3.0, 4.0]

    def check_paths(self, alg):
        self.assertEqual(alg.number_of_paths, len(self.paths))
        for k in range(alg.number_of_paths):
            self.assertEqual(alg.get_path(k), self.paths[k])
            self.assertEqual(alg.get_total_cost(k), self.total_costs[k])
        self.assertEqual(alg.path, self.paths[0])

    def test_forward(self):
        alg = BiDirectional(
            self.G,
            self.max_res,
            self.min_res,
            direction="forward",
            multiple_paths=True,
        )
        alg.run()
        self.check_paths(alg)

    def test_backward(self):
        alg = BiDirectional(
            self.G,
            self.max_res,
            self.min_res,
            direction="backward",
            multiple_paths=True,
        )
        alg.run()
        self.check_paths(alg)

    def test_negative_cost_paths(self):
        alg = BiDirectional(
            self.G,
            self.max_res,
            self.min_res,
            direction="forward",
            multiple_paths=True,
        )
        alg.run()
        negative = [
            alg.get_path(k)
            for k in range(alg.number_of_paths)
            if alg.get_total_cost(k) < 0
        ]
        self.assertEqual(negative, self.paths[:2])

    def test_consumed_resources(self):
        alg = BiDirectional(
            self.G,
            self.max_res,
            self.min_res,
            direction="forward",
            multiple_paths=True,
        )
        alg.run()
        self.assertEqual(alg.get_consumed_resources(0), [3.0])
        self.assertEqual(alg.get_consumed_resources(2), [1.0])

    def test_index_out_of_range(self):
        alg = BiDirectional(
            self.G,
            self.max_res,
            self.min_res,
            direction="forward",
            multiple_paths=True,
        )
        alg.run()
        self.assertRaises(IndexError, alg.get_path, alg.number_of_paths)
        self.assertRaises(IndexError, alg.get_total_cost, -1)

    def test_default(self):
        alg = BiDirectional(self.G, self.max_res, self.min_res, direction="forward")
        alg.run()
        self.assertEqual(alg.number_of_paths, 0)
        self.assertEqual(alg.path, self.paths[0])

    def test_both_direction(self):
        self.assertRaises(
            Exception,
            BiDirectional,
            self.G,
            self.max_res,
            self.min_res,
            multiple_paths=True,
        )

    def test_index_error_cpp(self):
        alg = BiDirectional(
            self.G,
            self.max_res,
            self.min_res,
            direction="forward",
            multiple_paths=True,
        )
        alg.run()
        self.assertRaises(IndexError, alg.bidirectional_cpp.getPathk, 100)
