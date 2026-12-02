from cspy import BiDirectional
from networkx import DiGraph

from utils import TestingBase


class TestsMinResSink(TestingBase):
    def setUp(self):
        self.max_res, self.min_res = [5, 13], [0, 4]
        self.G = DiGraph(directed=True, n_res=2)
        self.G.add_edge("Source", "A", res_cost=[1, 2], weight=1)
        self.G.add_edge("A", "B", res_cost=[1, 2], weight=1)
        self.G.add_edge("B", "Sink", res_cost=[1, 2], weight=1)
        self.G.add_edge("Source", "Sink", res_cost=[2, 1], weight=-5)

        self.result_path = ["Source", "A", "B", "Sink"]
        self.total_cost = 3.0
        self.consumed_resources = [3.0, 6.0]

    def test_both(self):
        alg = BiDirectional(self.G, self.max_res, self.min_res)
        alg.run()
        self.check_result(
            alg, self.result_path, self.total_cost, self.consumed_resources
        )
