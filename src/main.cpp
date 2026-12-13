#include "graph/graph.hpp"
int main(int argc, char** argv) {
    try {
        if (argc == 1) {
            course::WeightedGraph g(4);
            g.add_edge(1, 2, 2);
            g.add_edge(2, 3, 3);
            g.add_edge(1, 3, 8);
            auto forest = g.minimum_spanning_forest();
            std::cout << "Forest weight = " << forest.weight
                      << ", components = " << forest.components << '\n';
            return 0;
        }
        if (argc != 2) throw std::invalid_argument("usage: graph_demo [problem-number]");
        course::CourseProblems{}.run(std::stoi(argv[1]), std::cin, std::cout);
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
