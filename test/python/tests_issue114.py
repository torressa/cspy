# Imports
from cspy import BiDirectional
from networkx import DiGraph
from numpy import array

from utils import TestingBase


class TestsIssue114(TestingBase):
    """
    Tests for issue #114
    https://github.com/torressa/cspy/issues/114
    """

    def setUp(self):
        self.max_res, self.min_res = [4, 20], [2, 0]
        self.G = DiGraph(directed=True, n_res=2)
        self.G.add_edge("Source", "A", res_cost=[1, 2], weight=0)
        self.G.add_edge("A", "B", res_cost=[1, 0.3], weight=0)
        self.G.add_edge("A", "C", res_cost=[1, 0.1], weight=0)
        self.G.add_edge("B", "C", res_cost=[1, 3], weight=-10)
        self.G.add_edge("B", "Sink", res_cost=[1, 2], weight=10)
        self.G.add_edge("C", "Sink", res_cost=[1, 10], weight=0)

        self.result_path = ["Source", "A", "B", "C", "Sink"]
        self.total_cost = -10.0
        self.consumed_resources = [4.0, 15.3]

    def test_both_elementary(self):
        alg = BiDirectional(self.G, self.max_res, self.min_res, elementary=True)
        alg.run()
        self.check_result(
            alg, self.result_path, self.total_cost, self.consumed_resources, almost=True
        )

    def test_both(self):
        alg = BiDirectional(self.G, self.max_res, self.min_res)
        alg.run()
        self.check_result(
            alg, self.result_path, self.total_cost, self.consumed_resources, almost=True
        )

    def test_forward_elementary(self):
        alg = BiDirectional(
            self.G, self.max_res, self.min_res, elementary=True, direction="forward"
        )
        alg.run()
        self.check_result(
            alg, self.result_path, self.total_cost, self.consumed_resources, almost=True
        )

    def test_forward(self):
        alg = BiDirectional(self.G, self.max_res, self.min_res, direction="forward")
        alg.run()
        self.check_result(
            alg, self.result_path, self.total_cost, self.consumed_resources, almost=True
        )

    def test_backward(self):
        alg = BiDirectional(self.G, self.max_res, self.min_res, direction="backward")
        alg.run()
        self.check_result(
            alg, self.result_path, self.total_cost, self.consumed_resources, almost=True
        )


class TestsIssue114Dominance(TestingBase):
    """
    Labels that have not reached a positive minimum resource must not dominate
    labels that still can.
    """

    def setUp(self):
        self.max_res, self.min_res = [5, 4], [0, 2]
        self.G = DiGraph(directed=True, n_res=2)
        self.G.add_edge("Source", "A", res_cost=[1, 2], weight=1)
        self.G.add_edge("Source", "Sink", res_cost=[3, 1], weight=3)
        self.G.add_edge("A", "B", res_cost=[3, 1], weight=-2)
        self.G.add_edge("A", "Sink", res_cost=[2, 1], weight=5)
        self.G.add_edge("B", "Sink", res_cost=[1, 1], weight=5)

        self.result_path = ["Source", "A", "B", "Sink"]
        self.total_cost = 4.0
        self.consumed_resources = [5.0, 4.0]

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
