#pragma once
#include "common.hpp"
namespace course::detail {
using namespace std;
class Planarity {
    static constexpr int N = 2505;

    vector<pair<int, int>> edges;
    vector<vector<pair<int, int>>> adj;
    vector<int> dfn, low, stk;
    int timer;
    bool answer;

    // 判断一个点双连通分量。
    bool dmp(const vector<int>& block) {
        vector<int> number(adj.size(), -1);
        vector<pair<int, int>> es;
        int n = 0;

        for (int id : block) {
            auto [u, v] = edges[id];
            if (number[u] == -1) number[u] = n++;
            if (number[v] == -1) number[v] = n++;
            es.push_back({number[u], number[v]});
        }

        int m = es.size();
        if (m > 3 * n - 6) return false;

        vector<vector<pair<int, int>>> g(n);//当前块的局部邻接表
        for (int i = 0; i < m; i++) {
            auto [u, v] = es[i];
            g[u].push_back({v, i});
            g[v].push_back({u, i});
        }

        vector<int> dep(n, -1), fa(n), fe(n), cycle;
        vector<bool> inH(n), used(m);//inH[u] 表示 u 是否在当前的 H 中，used[i] 表示第 i 条边是否已经使用过。

        // 找一个圈作为初始 H。
        function<bool(int, int)> findCycle = [&](int u, int pe) {//U：当前顶点，PE：父边编号
            for (auto [v, id] : g[u]) {
                if (id == pe) continue;
                if (dep[v] == -1) {
                    dep[v] = dep[u] + 1;
                    fa[v] = u;
                    fe[v] = id;
                    if (findCycle(v, id)) return true;
                } else if (dep[v] < dep[u]) {
                    cycle.push_back(v);
                    for (int x = u; x != v; x = fa[x]) {
                        cycle.push_back(x);
                        used[fe[x]] = true;
                    }
                    used[id] = true;
                    return true;
                }
            }
            return false;
        };

        dep[0] = 0;
        findCycle(0, -1);
        for (int u : cycle) inH[u] = true;

        // 一个圈将平面分成两个面。
        vector<vector<int>> faces = {cycle, cycle};
        int done = cycle.size();

        while (done < m) {
            vector<int> belong(n, -1);// belong[u] 表示 H外的点 u 属于哪个片段，-1 表示还没有归属。
            vector<vector<int>> fixed;// fixed[c] 表示第 c 个片段的固定点集合。
            vector<int> chord;// chord[c] 表示第 c 个片段的弦，-1 表示没有弦。

            // 第一类 H 片段，H 外的连通分量及其固定点。
            for (int s = 0; s < n; s++) {
                if (inH[s] || belong[s] != -1) continue;
                int c = fixed.size();
                fixed.push_back({});
                chord.push_back(-1);

                vector<int> q = {s};
                belong[s] = c;
                bitset<N> seen;

                for (int k = 0; k < (int)q.size(); k++) {
                    for (auto [v, id] : g[q[k]]) {
                        if (inH[v]) {
                            if (!seen[v]) {
                                seen[v] = true;
                                fixed[c].push_back(v);
                            }
                        } else if (belong[v] == -1) {
                            belong[v] = c;
                            q.push_back(v);
                        }
                    }
                }
            }

            // 第二类 H 片段，两端在 H 中的未使用边。
            for (int id = 0; id < m; id++) {
                auto [u, v] = es[id];
                if (!used[id] && inH[u] && inH[v]) {
                    fixed.push_back({u, v});
                    chord.push_back(id);
                }
            }

            vector<bitset<N>> onFace(faces.size());
            for (int f = 0; f < (int)faces.size(); f++)
                for (int u : faces[f])
                    onFace[f][u] = true;

            int chosen = -1, face = -1;

            // 找可用面，优先选择只有一个可用面的片段。
            for (int c = 0; c < (int)fixed.size(); c++) {
                int count = 0, first = -1;

                for (int f = 0; f < (int)faces.size(); f++) {
                    bool ok = true;
                    for (int u : fixed[c]) {
                        if (!onFace[f][u]) {
                            ok = false;
                            break;
                        }
                    }
                    if (ok) {
                        if (first == -1) first = f;
                        count++;
                    }
                }

                if (count == 0) return false;
                if (chosen == -1 || count == 1) {
                    chosen = c;
                    face = first;
                }
                if (count == 1) break;
            }

            vector<int> path, pathEdges;

            if (chord[chosen] != -1) {
                int id = chord[chosen];
                path = {es[id].first, es[id].second};
                pathEdges = {id};
            } else {
                // 在选中片段内找两个固定点之间的路径。
                int s = fixed[chosen][0], t = -1;
                vector<int> pre(n, -1), via(n), q = {s};
                pre[s] = s;

                for (int k = 0; k < (int)q.size() && t == -1; k++) {
                    int u = q[k];
                    for (auto [v, id] : g[u]) {
                        if (used[id] || pre[v] != -1) continue;

                        if (inH[v]) {
                            if (u == s) continue;
                            pre[v] = u;
                            via[v] = id;
                            t = v;
                            break;
                        }

                        if (belong[v] != chosen) continue;
                        pre[v] = u;
                        via[v] = id;
                        q.push_back(v);
                    }
                }

                if (t == -1) return false;
                for (int v = t; v != s; v = pre[v]) {
                    path.push_back(v);
                    pathEdges.push_back(via[v]);
                }
                path.push_back(s);
                reverse(path.begin(), path.end());
            }

            // 将路径插入选中的面，把它分成两个面。
            auto& boundary = faces[face];
            int len = boundary.size();
            int a = find(boundary.begin(), boundary.end(),
                         path.front()) - boundary.begin();
            int b = find(boundary.begin(), boundary.end(),
                         path.back()) - boundary.begin();

            vector<int> f1, f2;
            for (int i = a; ; i = (i + 1) % len) {
                f1.push_back(boundary[i]);
                if (i == b) break;
            }
            for (int i = (int)path.size() - 2; i >= 1; i--)
                f1.push_back(path[i]);

            for (int i = b; ; i = (i + 1) % len) {
                f2.push_back(boundary[i]);
                if (i == a) break;
            }
            for (int i = 1; i + 1 < (int)path.size(); i++)
                f2.push_back(path[i]);

            faces[face] = move(f1);
            faces.push_back(move(f2));

            for (int u : path) inH[u] = true;
            for (int id : pathEdges) used[id] = true;
            done += pathEdges.size();
        }

        return true;
    }

    // 拆分点双连通分量。
    void tarjan(int u, int pe) {
        dfn[u] = low[u] = ++timer;

        for (auto [v, id] : adj[u]) {
            if (!answer) return;
            if (id == pe) continue;

            if (!dfn[v]) {
                stk.push_back(id);
                tarjan(v, id);
                if (!answer) return;

                low[u] = min(low[u], low[v]);
                if (low[v] >= dfn[u]) {
                    vector<int> block;
                    int e;
                    do {
                        e = stk.back();
                        stk.pop_back();
                        block.push_back(e);
                    } while (e != id);

                    // 单条边是桥，直接通过。
                    if (block.size() > 1 && !dmp(block)) {
                        answer = false;
                        return;
                    }
                }
            } else if (dfn[v] < dfn[u]) {
                stk.push_back(id);
                low[u] = min(low[u], dfn[v]);
            }
        }
    }

    public:
    void execute(std::istream& input, std::ostream& output) {
    
    

        int T;
        input >> T;
        while (T--) {
            int n, m;
            input >> n >> m;

            edges.resize(m);
            adj.assign(n + 1, {});
            for (int i = 0; i < m; i++) {
                auto& [u, v] = edges[i];
                input >> u >> v;
                adj[u].push_back({v, i});
                adj[v].push_back({u, i});
            }

            answer = !(n >= 3 && m > 3 * n - 6);
            dfn.assign(n + 1, 0);
            low.assign(n + 1, 0);
            stk.clear();
            timer = 0;

            for (int u = 1; u <= n && answer; u++)
                if (!dfn[u]) tarjan(u, -1);

            output << (answer ? "YES\n" : "NO\n");
        }
    }
};

}
