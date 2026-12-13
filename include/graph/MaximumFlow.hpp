#pragma once
#include "flow.hpp"
namespace course::detail {
class MaximumFlow {
public:
    void execute(std::istream& input, std::ostream& output) {
        int n, m, s, t;
        input >> n >> m >> s >> t;
        FlowNetwork network(n);
        for (int i = 0; i < m; ++i) {
            int u, v;
            long long capacity;
            input >> u >> v >> capacity;
            network.add_arc(u, v, capacity);
        }
        output << network.maximum_flow(s, t) << '\n';
    }
};
}
