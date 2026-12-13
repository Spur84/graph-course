#include "graph/graph.hpp"
using namespace course;
void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}
std::string solve(int id, const char* data) {
    std::istringstream input(data);
    std::ostringstream output;
    CourseProblems{}.run(id, input, output);
    return output.str();
}
int main() {
    GraphPair pair(3);
    pair.toggle_edges(1, {{1,2}});
    pair.toggle_edges(2, {{2,1}});
    check(pair.intersection_union_edge_counts() == std::make_pair(1LL,1LL), "intersection");
    pair.complement(2);
    check(pair.intersection_union_edge_counts() == std::make_pair(0LL,3LL), "complement");
    GraphAlgorithms path(3, {{1,2},{2,3}});
    check(path.is_bipartite() && path.articulation_points() == std::vector<int>{2}, "path");
    check(path.euler_trail().size() == 3, "Euler trail");
    WeightedGraph g(4);
    g.add_edge(1,2,-2); g.add_edge(2,3,3); g.add_edge(1,3,8);
    auto forest = g.minimum_spanning_forest();
    check(forest.weight == 1 && forest.components == 2 && forest.edges.size() == 2, "forest");
    check(g.greedy_coloring() == std::vector<int>({0,1,2,3,1}), "vertex coloring");
    check(g.maximal_independent_set() == std::vector<int>({1,4}), "independent set");
    for (int id : {1,7}) check(solve(id,"2 1 1 5\n1 2 2\n") == "4\n", "single source");
    check(solve(1,"2 1 1 5\n1 2 2\n2\n") == "4\n", "fixed target");
    check(solve(4,"3 2 2\n1 2\n2 3\n1 1 3\n2 1 2 3\n") == "2\n2\n", "preserver");
    check(solve(5,"1 0\n") == "1\n1 1\n", "isolated block");
    check(solve(6,"1\n2 2 3\n1 1\n1 2\n2 1\n") == "2\n", "matching");
    check(solve(8,"2 1\n1 2 -2\n") == "5 3 ", "Johnson");
    check(solve(9,"2\n0 1\n2 3\n") == "3\n", "maximum tree");
    check(solve(10,"2\n2 2\n0 1\n1 0\n2 1\n0 1\n") == "1\n0\n", "SCC");
    check(solve(11,"3 3 1 3\n1 2 2\n2 3 4\n1 3 1\n") == "3\n", "flow");
    check(solve(12,"2\n2 1\n1 2\n1 0\n") == "1\n1 2\n-1\n", "edge cover");
    std::istringstream colors(solve(13,"1\n3 3\n1 2\n2 3\n3 1\n"));
    int a,b,c;
    check((colors >> a >> b >> c) && a!=b && b!=c && a!=c, "triangle colors");
    check(solve(14,"2\n3 3\n1 2\n2 3\n3 1\n6 9\n1 4\n1 5\n1 6\n2 4\n2 5\n2 6\n3 4\n3 5\n3 6\n") == "YES\nNO\n", "planarity");
}
