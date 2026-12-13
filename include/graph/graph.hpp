#pragma once
#include "GraphAlgorithms.hpp"
#include "GraphPair.hpp"
#include "problems.hpp"
#include "flow.hpp"

namespace course {
// Undirected, loop-free graph. Vertex numbers start at one.
class WeightedGraph {
    struct Edge { int u, v, weight; };
    std::vector<Edge> edges_;
    std::vector<std::vector<int>> neighbors_;
    void check(int u) const {
        if (u < 1 || u > size()) throw std::out_of_range("vertex");
    }
public:
    explicit WeightedGraph(int n) {
        if (n < 0) throw std::invalid_argument("negative vertex count");
        neighbors_.resize(static_cast<size_t>(n) + 1);
    }
    int size() const { return static_cast<int>(neighbors_.size() - 1); }
    void add_edge(int u, int v, int weight = 1) {
        check(u);
        check(v);
        if (u == v) throw std::invalid_argument("loop");
        edges_.push_back({u, v, weight});
        neighbors_[u].push_back(v);
        neighbors_[v].push_back(u);
    }
    struct Forest {
        long long weight = 0;
        std::vector<std::pair<int,int>> edges;
        int components;
    };
    Forest minimum_spanning_forest() const {
        Forest result{0, {}, size()};
        auto sorted = edges_;
        std::stable_sort(sorted.begin(), sorted.end(),
            [](const Edge& a, const Edge& b){ return a.weight < b.weight; });
        std::vector<int> parent(neighbors_.size(), -1);
        auto root = [&](int u) {
            int r = u;
            while (parent[r] >= 0) r = parent[r];
            while (u != r) {
                int next = parent[u];
                parent[u] = r;
                u = next;
            }
            return r;
        };
        for (const auto& edge : sorted) {
            int a = root(edge.u), b = root(edge.v);
            if (a == b) continue;
            if (parent[a] > parent[b]) std::swap(a,b);
            parent[a] += parent[b];
            parent[b] = a;
            result.edges.emplace_back(edge.u,edge.v);
            result.weight += edge.weight;
            --result.components;
        }
        return result;
    }
    std::vector<int> greedy_coloring() const {
        std::vector<int> color(neighbors_.size()), marked(neighbors_.size());
        for (int u = 1; u <= size(); ++u) {
            for (int v : neighbors_[u]) marked[color[v]] = u;
            int c = 1;
            while (marked[c] == u) ++c;
            color[u] = c;
        }
        return color;
    }
    std::vector<int> maximal_independent_set() const {
        std::vector<bool> covered(neighbors_.size());
        std::vector<int> chosen;
        for (int u = 1; u <= size(); ++u) {
            if (covered[u]) continue;
            chosen.push_back(u);
            for (int v : neighbors_[u]) covered[v] = true;
        }
        return chosen;
    }
};
}

