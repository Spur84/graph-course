#pragma once
#include "common.hpp"
namespace course::detail {
using namespace std;
class JohnsonDistances {
    using ll=long long;
    static constexpr ll INF = 1LL << 60;

    struct Edge{
        int u,v;
        ll w;
    };
    struct Node{
        int v;
        ll w;
    };
    public:
    void execute(std::istream& input, std::ostream& output) {
    
    
        int n,m;
        input>>n>>m;
        vector<Edge> edges(m);
        for(int i=0;i<m;i++){
            input>>edges[i].u>>edges[i].v>>edges[i].w;
        }
        vector<ll> h(n+1,0);
        for(int i=1;i<n;i++){
            bool changed=false;
            for(int j=0;j<m;j++){
                int u=edges[j].u;
                int v=edges[j].v;
                ll w=edges[j].w;
                if(h[u]+w<h[v]){
                    h[v]=h[u]+w;
                    changed=true;
                }
            }
            if(!changed) break;
        }
        for (const auto& edge : edges) {
            if (h[edge.u] + edge.w < h[edge.v]) throw domain_error("negative cycle");
        }
        vector<vector<Node>> graph(n+1);
        for(int i=0;i<m;i++){
            int u=edges[i].u;
            int v=edges[i].v;
            ll w=edges[i].w;
            graph[u].push_back({v,w+h[u]-h[v]});
        }
        for(int s=1;s<=n;s++){
            ll ans=0;
            vector<ll> dist(n+1,INF);
            priority_queue<pair<ll,int>,vector<pair<ll,int>>,greater<pair<ll,int>>> pq;
            dist[s]=0;
            pq.push({0,s});
            while(!pq.empty()){
                auto [d,u]=pq.top();
                pq.pop();
                if(d!=dist[u]) continue;
                for(auto [v,w]:graph[u]){
                    if(dist[u]+w<dist[v]){
                        dist[v]=dist[u]+w;
                        pq.push({dist[v],v});
                    }
                }
            }
            for(int j=1;j<=n;j++){
                ll distance=0;
                if(dist[j]<INF) distance=dist[j]+h[j]-h[s];
                ans ^= j+abs(distance);
            }
            output << ans << " ";
        }
        return;
    }
};

}
