#pragma once
#include "common.hpp"
namespace course::detail {
using namespace std;
class SourceSensitivity {
    using ll=long long;
    struct Edge{
        int u,v;
        ll w;
    };
    public:
    void execute(std::istream& input, std::ostream& output) {
    
    
        int n,m,s;
        ll M;
        input>>n>>m>>s>>M;
        vector<Edge> edges(m);
        vector<vector<pair<int,ll>>> graph(n+1);
        for(int i=0;i<m;i++){
            input>>edges[i].u>>edges[i].v>>edges[i].w;
            int u=edges[i].u;
            int v=edges[i].v;
            ll w=edges[i].w;
            graph[u].push_back({v,w});
            graph[v].push_back({u,w});
        }
        const ll INF=numeric_limits<ll>::max()/4;
        vector<ll> dist(n+1,INF);
        dist[s]=0;
        priority_queue<pair<ll,int>,vector<pair<ll,int>>,greater<pair<ll,int>>> pq;
        pq.push({0,s});
        while(!pq.empty()){
            auto [d,u]=pq.top();
            pq.pop();
            if(d!=dist[u])continue;
            for(auto [v,w]:graph[u]){
                if(dist[v]>dist[u]+w){
                    dist[v]=dist[u]+w;
                    pq.push({dist[v],v});
                }
            }
        }
        vector<int> cnt(n+1,0);// cnt[i]表示从s到i的最短路径中节点i的入边数量
        for(int i=0;i<m;i++){
            int u=edges[i].u;
            int v=edges[i].v;
            ll w=edges[i].w;
            if(dist[u]+w==dist[v])cnt[v]++;
            if(dist[v]+w==dist[u])cnt[u]++;
        }
        ll ans=0;
        for(int i=0;i<m;i++){
            int u=edges[i].u;
            int v=edges[i].v;
            ll w=edges[i].w;
            ll delta=abs(dist[u]-dist[v]);
            ans+=max(0LL,delta-1);
            if(dist[u]+w==dist[v] && cnt[v]==1)ans+=M-w;
            if(dist[v]+w==dist[u] && cnt[u]==1)ans+=M-w;
        }
        output<<ans<<endl;
        return;
    }
};

}
