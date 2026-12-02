import unittest
from os.path import abspath, dirname, join
from networkx import DiGraph, read_graphml

from cspy import BiDirectional
from utils import TestingBase


def load_graph():
    G = read_graphml(join(dirname(abspath(__file__)), "data", "graph104.graphml"))
    for e in G.edges(data=True):
        e[2]["res_cost"] = [e[2]["res_cost"]]
        e[2]["weight"] = round(e[2]["weight"], 5)
    return G


@unittest.skip("Skipping test104")
class TestsIssue104(TestingBase):
    """
    Tests for issue #104
    https://github.com/torressa/cspy/issues/104
    """

    def setUp(self):
        self.max_res = [50]
        self.min_res = [0]

        # This works
        self.G = load_graph()

        self.result_path = ["Source", "1", "65", "69", "5", "9", "Sink"]
        self.total_cost = -23.22
        self.consumed_resources = [50.0]

    def test_forward_elementary(self):
        alg = BiDirectional(
            self.G,
            self.max_res,
            self.min_res,
            elementary=True,
            direction="forward",
        )

        alg.run()
        self.check_result(
            alg, self.result_path, self.total_cost, self.consumed_resources, almost=True
        )

    # TODO: this is very broken
    # def test_both_elementary(self):
    #     alg = BiDirectional(
    #         self.G,
    #         self.max_res,
    #         self.min_res,
    #         # elementary=True,
    #         two_cycle_elimination=True,
    #     )
    #     alg.run()
    #     self.check_result(
    #         alg, self.result_path, self.total_cost, self.consumed_resources
    #     )
    #


class TestsIssue104Join(TestingBase):
    """
    The pruning when joining the forward and backward labels has to take into
    account the weight of the edge between them, which can be negative.
    https://github.com/torressa/cspy/issues/104
    """

    def setUp(self):
        self.max_res, self.min_res = [8], [0]
        self.G = DiGraph(directed=True, n_res=1)
        self.G.add_edge("Source", "N1", res_cost=[3], weight=3.83)
        self.G.add_edge("Source", "N2", res_cost=[1], weight=3.53)
        self.G.add_edge("Source", "N0", res_cost=[1], weight=2.55)
        self.G.add_edge("N0", "N2", res_cost=[1], weight=0.5)
        self.G.add_edge("N0", "N1", res_cost=[1], weight=-1.54)
        self.G.add_edge("N1", "N3", res_cost=[2], weight=-5.48)
        self.G.add_edge("N1", "N2", res_cost=[1], weight=0.57)
        self.G.add_edge("N2", "N0", res_cost=[3], weight=-2.81)
        self.G.add_edge("N2", "N1", res_cost=[3], weight=4.48)
        self.G.add_edge("N2", "N3", res_cost=[1], weight=4.11)
        self.G.add_edge("N3", "N0", res_cost=[2], weight=4.93)
        self.G.add_edge("N3", "N1", res_cost=[2], weight=-1.79)
        self.G.add_edge("N3", "Sink", res_cost=[1], weight=4.09)

        self.result_path = ["Source", "N2", "N0", "N1", "N3", "Sink"]
        self.total_cost = -2.21
        self.consumed_resources = [8.0]

    def test_both_elementary(self):
        alg = BiDirectional(self.G, self.max_res, self.min_res, elementary=True)
        alg.run()
        self.check_result(
            alg,
            self.result_path,
            self.total_cost,
            self.consumed_resources,
            almost=True,
        )

    def test_forward_elementary(self):
        alg = BiDirectional(
            self.G,
            self.max_res,
            self.min_res,
            direction="forward",
            elementary=True,
        )
        alg.run()
        self.check_result(
            alg,
            self.result_path,
            self.total_cost,
            self.consumed_resources,
            almost=True,
        )


class TestsIssue104ZeroResource(TestingBase):
    """
    Edges that do not consume the critical resource (e.g. into the Sink) must
    not be counted as consuming one unit by the backward search.
    https://github.com/torressa/cspy/issues/104
    """

    def setUp(self):
        self.max_res, self.min_res = [20], [0]
        self.G = DiGraph(directed=True, n_res=1)
        self.G.add_edge("Source", "A", res_cost=[10], weight=-5)
        self.G.add_edge("A", "B", res_cost=[10], weight=-5)
        self.G.add_edge("B", "Sink", res_cost=[0], weight=-1)
        self.G.add_edge("Source", "Sink", res_cost=[10], weight=0)

        self.result_path = ["Source", "A", "B", "Sink"]
        self.total_cost = -11
        self.consumed_resources = [20]

    def test_both(self):
        alg = BiDirectional(self.G, self.max_res, self.min_res)
        alg.run()
        self.check_result(
            alg, self.result_path, self.total_cost, self.consumed_resources
        )

    def test_forward(self):
        alg = BiDirectional(self.G, self.max_res, self.min_res, direction="forward")
        alg.run()
        self.check_result(
            alg, self.result_path, self.total_cost, self.consumed_resources
        )

    def test_backward(self):
        alg = BiDirectional(self.G, self.max_res, self.min_res, direction="backward")
        alg.run()
        self.check_result(
            alg, self.result_path, self.total_cost, self.consumed_resources
        )

    def test_both_elementary(self):
        alg = BiDirectional(self.G, self.max_res, self.min_res, elementary=True)
        alg.run()
        self.check_result(
            alg, self.result_path, self.total_cost, self.consumed_resources
        )


class TestsIssue104Graph(TestingBase):
    """
    The graph of the issue has edges into the Sink that do not consume the
    critical resource, and the optimal path uses all of it.
    https://github.com/torressa/cspy/issues/104
    """

    def setUp(self):
        self.max_res, self.min_res = [50], [0]
        self.G = load_graph()
        self.total_cost = -23.22378

    def test_both_elementary(self):
        alg = BiDirectional(self.G, self.max_res, self.min_res, elementary=True)
        alg.run()
        self.assertAlmostEqual(alg.total_cost, self.total_cost, places=4)
        self.assertEqual(alg.path[0], "Source")
        self.assertEqual(alg.path[-1], "Sink")
        self.assertEqual(len(set(alg.path)), len(alg.path))
        self.assertEqual(alg.consumed_resources, [50.0])
