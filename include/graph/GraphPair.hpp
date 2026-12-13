#pragma once
#include "common.hpp"
namespace course {
using namespace std;

class GraphPair {
private:
    int n_nodes;
    int rev1, rev2;
    long long cnt[4];
    long long Total;
    std::unordered_map<long long, int> edges_state;
public:
    explicit GraphPair(int n): n_nodes(n), rev1(0), rev2(0) {
        cnt[0] = cnt[1] = cnt[2] = cnt[3] = 0;
        Total = static_cast<long long>(n) * (n - 1) / 2;
    }

    void toggle_edges(
        int graph_id,
        const std::vector<std::pair<int, int>>& edges
    ){
        int bit = (graph_id == 1) ? 1 : 2;
        for (const auto& edge : edges) {
            long long u = edge.first;
            long long v = edge.second;
            if (u > v) std::swap(u, v);
            long long key = (u << 32) | v;
            
            int old_state = 0;
            auto it = edges_state.find(key);
            if (it != edges_state.end()) {
                old_state = it->second;
            }
            
            // 计算异或切换后的新底层状态
            int new_state = old_state ^ bit;
            
            // 更新各底层状态数量统计
            if (old_state != 0) cnt[old_state]--;
            if (new_state != 0) {
                cnt[new_state]++;
                if (it != edges_state.end()) {
                    it->second = new_state;
                } else {
                    edges_state[key] = new_state;
                }
            } else {
                // 如果一条边在两张底图里都不存在了，节省内存予以抹除
                if (it != edges_state.end()) {
                    edges_state.erase(it);
                }
            }
        }
    }
    void complement(int graph_id){
        if (graph_id == 1) {
            rev1 ^= 1;
        } else if (graph_id == 2) {
            rev2 ^= 1;
        }
    }

    std::pair<long long, long long> edge_counts() const{
        long long cnt0 = Total - cnt[1] - cnt[2] - cnt[3];
        long long current_cnt[4] = {cnt0, cnt[1], cnt[2], cnt[3]};
        long long e1 = 0, e2 = 0;
        
        // 遍历所有可能的 4 种基础状态
        for (int s = 0; s < 4; ++s) {
            // 解析出基础状态并结合翻转标记得出表象状态
            int g1 = (s & 1) ^ rev1;
            int g2 = ((s >> 1) & 1) ^ rev2;
            
            if (g1) e1 += current_cnt[s];
            if (g2) e2 += current_cnt[s];
        }
        return {e1, e2};
    }
    std::pair<long long, long long> intersection_union_edge_counts() const{
        long long cnt0 = Total - cnt[1] - cnt[2] - cnt[3];
        long long current_cnt[4] = {cnt0, cnt[1], cnt[2], cnt[3]};
        long long intersection_cnt = 0, union_cnt = 0;
            
        for (int s = 0; s < 4; ++s) {
            int g1 = (s & 1) ^ rev1;
            int g2 = ((s >> 1) & 1) ^ rev2;
                
            if (g1 && g2) intersection_cnt += current_cnt[s];
            if (g1 || g2) union_cnt += current_cnt[s];
        }
        return {intersection_cnt, union_cnt};
    }
};


}
