#pragma once
#include "common.hpp"
namespace course::detail {
using namespace std;
class EdgeColoring {
    using Edge = pair<int, int>;

    int otherEnd(const Edge& e, int u) {
        return e.first == u ? e.second : e.first;
    }

    // edges 中左侧顶点编号为 [0, p)，右侧顶点编号为 [p, 2p)。
    vector<int> perfectMatching(const vector<Edge>& edges,
                                const vector<int>& ids, int p) {
        vector<int> head(p, -1), next(ids.size());
        for (int i = 0; i < static_cast<int>(ids.size()); ++i) {
            int u = edges[ids[i]].first;
            next[i] = head[u];
            head[u] = i;
        }

        vector<int> leftEdge(p, -1), rightMate(p, -1);
        vector<int> dist(p), current(p), bfsQueue(p);
        vector<int> path;
        path.reserve(p);

        int matched = 0;
        while (matched < p) {
            fill(dist.begin(), dist.end(), -1);
            int front = 0, back = 0;

            for (int u = 0; u < p; ++u) {
                if (leftEdge[u] == -1) {
                    dist[u] = 0;
                    bfsQueue[back++] = u;
                }
            }

            // Hopcroft–Karp 的 BFS，寻找最短增广路的长度。
            int shortest = p + 1;
            while (front < back) {
                int u = bfsQueue[front++];
                if (dist[u] >= shortest) {
                    break;
                }

                for (int arc = head[u]; arc != -1; arc = next[arc]) {
                    int v = edges[ids[arc]].second - p;
                    int mate = rightMate[v];

                    if (mate == -1) {
                        shortest = dist[u] + 1;
                    } else if (dist[mate] == -1 && dist[u] + 1 < shortest) {
                        dist[mate] = dist[u] + 1;
                        bfsQueue[back++] = mate;
                    }
                }
            }

            current = head;
            for (int root = 0; root < p; ++root) {
                if (leftEdge[root] != -1 || dist[root] != 0) {
                    continue;
                }

                // 用 path 当栈，在分层图中找增广路。
                path.clear();
                int u = root;
                while (true) {
                    int arc = current[u];
                    if (arc == -1) {
                        dist[u] = -1;
                        if (path.empty()) {
                            break;
                        }
                        u = edges[path.back()].first;
                        path.pop_back();
                        continue;
                    }

                    current[u] = next[arc];
                    int id = ids[arc];
                    int v = edges[id].second - p;
                    int mate = rightMate[v];

                    if (mate == -1 && dist[u] + 1 == shortest) {
                        path.push_back(id);
                        for (int pathId : path) {
                            int left = edges[pathId].first;
                            int right = edges[pathId].second - p;
                            leftEdge[left] = pathId;
                            rightMate[right] = left;
                        }
                        ++matched;
                        break;
                    }

                    if (mate != -1 && dist[mate] == dist[u] + 1
                        && dist[mate] < shortest) {
                        path.push_back(id);
                        u = mate;
                    }
                }
            }
        }

        return leftEdge;
    }

    void splitEven(const vector<Edge>& edges, const vector<int>& ids, int p,
                   vector<int>& first, vector<int>& second) {
        vector<int> head(2 * p, -1), next(2 * ids.size());

        // 第 i 条边对应两条弧，编号为 2*i 和 2*i+1。
        for (int i = 0; i < static_cast<int>(ids.size()); ++i) {
            int u = edges[ids[i]].first;
            int v = edges[ids[i]].second;

            next[2 * i] = head[u];
            head[u] = 2 * i;
            next[2 * i + 1] = head[v];
            head[v] = 2 * i + 1;
        }

        vector<char> used(ids.size(), false);
        vector<pair<int, int>> st;  // 当前顶点、走到该顶点所用的边
        st.reserve(ids.size() + 1);

        for (int start = 0; start < 2 * p; ++start) {
            if (head[start] == -1) {
                continue;
            }

            st.emplace_back(start, -1);
            bool putInFirst = true;

            while (!st.empty()) {
                int u = st.back().first;
                int& arc = head[u];

                while (arc != -1 && used[arc / 2]) {
                    arc = next[arc];
                }

                if (arc == -1) {
                    int incoming = st.back().second;
                    st.pop_back();

                    // 按欧拉回路的逆序交替分边。
                    if (incoming != -1) {
                        if (putInFirst) {
                            first.push_back(incoming);
                        } else {
                            second.push_back(incoming);
                        }
                        putInFirst = !putInFirst;
                    }
                } else {
                    int i = arc / 2;
                    int id = ids[i];
                    used[i] = true;
                    arc = next[arc];
                    st.emplace_back(otherEnd(edges[id], u), id);
                }
            }
        }
    }

    void colorRegular(const vector<Edge>& edges, vector<int> ids,
                      int p, int degree, int firstColor, vector<int>& answer) {
        if (degree == 1) {
            for (int id : ids) {
                answer[id] = firstColor;
            }
            return;
        }

        if (degree % 2 == 1) {
            vector<int> matching = perfectMatching(edges, ids, p);
            for (int id : matching) {
                answer[id] = firstColor;
            }

            int remaining = 0;
            for (int id : ids) {
                if (answer[id] == 0) {
                    ids[remaining++] = id;
                }
            }
            ids.resize(remaining);

            --degree;
            ++firstColor;
        }

        vector<int> first, second;
        first.reserve(ids.size() / 2);
        second.reserve(ids.size() / 2);
        splitEven(edges, ids, p, first, second);
        vector<int>().swap(ids);

        int half = degree / 2;
        colorRegular(edges, move(first), p, half, firstColor, answer);
        colorRegular(edges, move(second), p, half, firstColor + half, answer);
    }

    void colorBipartite(const vector<Edge>& original, const vector<int>& degree,
                        const vector<int>& side, int delta, vector<int>& answer) {
        vector<int> load[2];
        vector<int> group(degree.size(), -1);

        // 同侧顶点依次装组，每组的总度数最多为 delta。
        for (int u = 1; u < static_cast<int>(degree.size()); ++u) {
            if (degree[u] == 0) {
                continue;
            }

            vector<int>& groups = load[side[u]];
            if (groups.empty() || groups.back() + degree[u] > delta) {
                groups.push_back(0);
            }

            group[u] = static_cast<int>(groups.size()) - 1;
            groups.back() += degree[u];
        }

        int p = static_cast<int>(max(load[0].size(), load[1].size()));
        load[0].resize(p, 0);
        load[1].resize(p, 0);

        int totalEdges = p * delta;
        vector<Edge> edges;
        edges.reserve(totalEdges);

        for (const Edge& e : original) {
            int u = e.first;
            int v = e.second;
            if (side[u] == 1) {
                swap(u, v);
            }
            edges.emplace_back(group[u], p + group[v]);
        }

        // 在左右两侧还有剩余度数的位置之间添加虚拟边。
        int u = 0, v = 0;
        while (u < p && v < p) {
            if (load[0][u] == delta) {
                ++u;
            } else if (load[1][v] == delta) {
                ++v;
            } else {
                int count = min(delta - load[0][u], delta - load[1][v]);
                for (int i = 0; i < count; ++i) {
                    edges.emplace_back(u, p + v);
                }
                load[0][u] += count;
                load[1][v] += count;
            }
        }

        vector<int> ids(totalEdges);
        iota(ids.begin(), ids.end(), 0);

        answer.resize(totalEdges, 0);
        colorRegular(edges, move(ids), p, delta, 1, answer);
        answer.resize(original.size());
    }

    int missingColor(int u, const vector<vector<int>>& incident) {
        int c = 1;
        while (incident[u][c] != -1) {
            ++c;
        }
        return c;
    }

    void removeColor(int id, const vector<Edge>& edges,
                     vector<vector<int>>& incident, vector<int>& answer) {
        int c = answer[id];
        incident[edges[id].first][c] = -1;
        incident[edges[id].second][c] = -1;
        answer[id] = 0;
    }

    void setColor(int id, int c, const vector<Edge>& edges,
                  vector<vector<int>>& incident, vector<int>& answer) {
        incident[edges[id].first][c] = id;
        incident[edges[id].second][c] = id;
        answer[id] = c;
    }

    void colorGeneral(const vector<Edge>& edges, int n, int delta,
                      vector<int>& answer) {
        // incident[u][c] 为顶点 u 上颜色 c 对应的边编号，-1 表示空闲。
        vector<vector<int>> incident(n + 1, vector<int>(delta + 2, -1));
        vector<int> seen(n + 1, -1);
        vector<int> fan, fanEdges, rotatedColors;
        vector<pair<int, int>> chain;  // 交替链上的边编号和交换后的颜色

        for (int id = 0; id < static_cast<int>(edges.size()); ++id) {
            int center = edges[id].first;
            int first = edges[id].second;
            int alpha = missingColor(center, incident);
            int beta = missingColor(first, incident);

            fan.clear();
            fanEdges.clear();
            fan.push_back(first);
            fanEdges.push_back(id);
            seen[first] = id;

            // 下一条扇形边的颜色，在当前扇形顶点处空闲。
            while (incident[center][beta] != -1) {
                int nextId = incident[center][beta];
                int v = otherEnd(edges[nextId], center);
                if (seen[v] == id) {
                    break;
                }

                fan.push_back(v);
                fanEdges.push_back(nextId);
                seen[v] = id;
                beta = missingColor(v, incident);
            }

            // 从中心出发，沿 beta、alpha 两种颜色交替走。
            chain.clear();
            int u = center;
            int c = beta;
            while (incident[u][c] != -1) {
                int edgeId = incident[u][c];
                int newColor = (c == beta ? alpha : beta);
                chain.emplace_back(edgeId, newColor);
                u = otherEnd(edges[edgeId], u);
                c = newColor;
            }

            for (const auto& step : chain) {
                removeColor(step.first, edges, incident, answer);
            }
            for (const auto& step : chain) {
                setColor(step.first, step.second, edges, incident, answer);
            }

            // 找到扇形中第一个缺 beta 的顶点，旋转到这个位置。
            int last = 0;
            while (incident[fan[last]][beta] != -1) {
                ++last;
            }

            rotatedColors.clear();
            for (int i = 1; i <= last; ++i) {
                rotatedColors.push_back(answer[fanEdges[i]]);
                removeColor(fanEdges[i], edges, incident, answer);
            }

            for (int i = 0; i < last; ++i) {
                setColor(fanEdges[i], rotatedColors[i], edges, incident, answer);
            }
            setColor(fanEdges[last], beta, edges, incident, answer);
        }
    }

    bool isBipartite(const vector<vector<int>>& adj, vector<int>& side) {
        queue<int> q;
        for (int start = 1; start < static_cast<int>(adj.size()); ++start) {
            if (side[start] != -1) {
                continue;
            }

            side[start] = 0;
            q.push(start);
            while (!q.empty()) {
                int u = q.front();
                q.pop();

                for (int v : adj[u]) {
                    if (side[v] == -1) {
                        side[v] = 1 - side[u];
                        q.push(v);
                    } else if (side[v] == side[u]) {
                        return false;
                    }
                }
            }
        }
        return true;
    }

    public:
    void execute(std::istream& input, std::ostream& output) {
    
    

        int T;
        input >> T;
        while (T--) {
            int n, m;
            input >> n >> m;

            vector<Edge> edges(m);
            vector<vector<int>> adj(n + 1);
            vector<int> degree(n + 1, 0);
            int delta = 0;

            for (int id = 0; id < m; ++id) {
                int u, v;
                input >> u >> v;
                edges[id] = {u, v};
                adj[u].push_back(v);
                adj[v].push_back(u);
                delta = max(delta, ++degree[u]);
                delta = max(delta, ++degree[v]);
            }

            if (m == 0) {
                output << '\n';
                continue;
            }

            vector<int> answer(m, 0);
            vector<int> side(n + 1, -1);
            if (isBipartite(adj, side)) {
                colorBipartite(edges, degree, side, delta, answer);
            } else {
                colorGeneral(edges, n, delta, answer);
            }

            for (int id = 0; id < m; ++id) {
                if (id > 0) {
                    output << ' ';
                }
                output << answer[id];
            }
            output << '\n';
        }

        return;
    }
};

}
