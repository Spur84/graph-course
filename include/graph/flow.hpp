#pragma once
#include "common.hpp"
namespace course {
class FlowNetwork {
    struct Arc { int to, reverse; long long capacity; };
    std::vector<std::vector<Arc>> graph_;
    void check(int u) const {
        if (u < 1 || static_cast<size_t>(u) >= graph_.size())
            throw std::out_of_range("vertex");
    }
public:
    explicit FlowNetwork(int n) {
        if (n < 0) throw std::invalid_argument("negative vertex count");
        graph_.resize(static_cast<size_t>(n) + 1);
    }
    void add_arc(int u, int v, long long capacity) {
        check(u); check(v);
        if (capacity < 0) throw std::invalid_argument("negative capacity");
        if (u == v) return;
        const int forward = static_cast<int>(graph_[u].size());
        const int reverse = static_cast<int>(graph_[v].size());
        graph_[u].push_back({v,reverse,capacity});
        graph_[v].push_back({u,forward,0});
    }
    long long maximum_flow(int s, int t) const {
        check(s); check(t);
        if (s == t) return 0;
        auto residual = graph_;
        long long total = 0;
        for (;;) {
            std::vector<int> parent(graph_.size(), -1), via(graph_.size());
            std::queue<int> pending;
            pending.push(s);
            parent[s] = s;
            while (!pending.empty() && parent[t] < 0) {
                int u = pending.front();
                pending.pop();
                for (size_t i = 0; i < residual[u].size(); ++i) {
                    const auto& edge = residual[u][i];
                    if (edge.capacity == 0 || parent[edge.to] >= 0) continue;
                    parent[edge.to] = u;
                    via[edge.to] = static_cast<int>(i);
                    pending.push(edge.to);
                }
            }
            if (parent[t] < 0) return total;
            long long amount = std::numeric_limits<long long>::max();
            for (int v = t; v != s; v = parent[v])
                amount = std::min(amount, residual[parent[v]][via[v]].capacity);
            if (total > std::numeric_limits<long long>::max() - amount)
                throw std::overflow_error("flow exceeds int64");
            for (int v = t; v != s; v = parent[v]) {
                auto& edge = residual[parent[v]][via[v]];
                edge.capacity -= amount;
                residual[v][edge.reverse].capacity += amount;
            }
            total += amount;
        }
    }
};
}
