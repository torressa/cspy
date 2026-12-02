# Imports
from os.path import abspath, dirname, join

from cspy import BiDirectional
from networkx import DiGraph

from utils import TestingBase


class TestsIssue75(TestingBase):
    """
    Tests for issue #75
    https://github.com/torressa/cspy/issues/75
    Bounds pruning must not change the optimal solution.
    Instance 5 from Beasley and Christofides (1989).
    """

    def setUp(self):
        path = join(
            dirname(abspath(__file__)),
            "..",
            "..",
            "benchmarks",
            "beasley_christofides_1989",
            "rcsp5.txt",
        )
        with open(path) as f:
            lines = f.read().split("\n")
        num_nodes, num_arcs, num_res = map(int, lines[0].split())
        self.min_res = list(map(float, lines[1].split()))
        self.max_res = list(map(float, lines[2].split()))
        self.G = DiGraph(directed=True, n_res=num_res)
        for line in lines[3 + num_nodes : 3 + num_nodes + num_arcs]:
            tail, head, weight, *res_cost = line.split()
            tail, head = int(tail), int(head)
            if head == 1 or tail == num_nodes:
                continue
            self.G.add_edge(
                "Source" if tail == 1 else ("Sink" if tail == num_nodes else tail),
                "Source" if head == 1 else ("Sink" if head == num_nodes else head),
                res_cost=list(map(float, res_cost)),
                weight=float(weight),
            )
        self.total_cost = 100.0

    def test_both(self):
        alg = BiDirectional(self.G, self.max_res, self.min_res, bounds_pruning=True)
        alg.run()
        self.assertEqual(alg.total_cost, self.total_cost)

    def test_forward(self):
        alg = BiDirectional(
            self.G,
            self.max_res,
            self.min_res,
            direction="forward",
            bounds_pruning=True,
        )
        alg.run()
        self.assertEqual(alg.total_cost, self.total_cost)

    def test_backward(self):
        alg = BiDirectional(
            self.G,
            self.max_res,
            self.min_res,
            direction="backward",
            bounds_pruning=True,
        )
        alg.run()
        self.assertEqual(alg.total_cost, self.total_cost)
