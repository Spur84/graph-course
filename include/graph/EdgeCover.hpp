#pragma once
#include "common.hpp"
namespace course::detail {
using namespace std;
class EdgeCover {
    static constexpr int MAXN =405;
    int n,m;
    vector<int> adj[MAXN];
    int match[MAXN];       // match[u] 是 u 的匹配对象
    int parent[MAXN];      // 沿增广路回溯时使用的父指针
    int base[MAXN];        // base[u] 是 u 所属的花的基点
    bool inQueue[MAXN];    // 顶点是否已经加入过本轮 BFS 的队列
    bool inBlossom[MAXN];  // 标记本次要合并的基点
    bool visited[MAXN];    // 用于寻找公共基点
    int find_common_base(int u,int v){
        for(int i=1;i<=n;i++) visited[i]=false;
        while(true){
            u=base[u];
            visited[u]=true;
            if(match[u]==0) break;
            u=parent[match[u]];
        }
        while(true){
            v=base[v];
            if(visited[v]) return v;
            v=parent[match[v]];
        }
    }
    void mark_path(int u,int b,int child){
        while(base[u]!=b){
            inBlossom[base[u]]=true;
            inBlossom[base[match[u]]]=true;
            parent[u]=child;
            child=match[u];
            u=parent[match[u]];
        }
    }
    int find_augmenting_path(int root){
        for(int i=1;i<=n;i++){
            parent[i]=0;
            base[i]=i;
            inQueue[i]=false;
        }
        queue<int> q;
        q.push(root);
        inQueue[root]=true;
        while(!q.empty()){
            int u=q.front();
            q.pop();
            for(int v:adj[u]){
                if(base[u]==base[v] || match[u]==v) continue;
                if(v==root || (match[v]!=0 && parent[match[v]]!=0)){
                    int b=find_common_base(u,v);
                    for(int j=0;j<=n;j++){
                        inBlossom[j]=false;
                    }
                    mark_path(u,b,v);
                    mark_path(v,b,u);
                    for(int x=1;x<=n;x++){
                        if(inBlossom[base[x]]){
                            base[x]=b;
                            if(!inQueue[x]){
                                q.push(x);
                                inQueue[x]=true;
                            }
                        }
                    }
                }else if(parent[v]==0){
                    parent[v]=u;
                    if(match[v]==0) return v;
                    if(!inQueue[match[v]]){
                        q.push(match[v]);
                        inQueue[match[v]]=true;
                    }
                }
            }
        }
        return 0;
    }
    void maximum_matching(){
        for(int i=1;i<=n;i++) match[i]=0;
        for(int root=1;root<=n;root++){
            if(match[root]!=0) continue;
            int v=find_augmenting_path(root);
            while(v!=0){
                int u=parent[v];
                int next=match[u];
                match[v]=u;
                match[u]=v;
                v=next;
            }
        }
    }
    public:
    void execute(std::istream& input, std::ostream& output) {
    
    
        int T;
        input>>T;
        while(T--){
            input>>n>>m;
            for(int u=1;u<=n;u++){
                adj[u].clear();
            }
            for(int i=0;i<m;i++){
                int u,v;
                input>>u>>v;
                adj[u].push_back(v);
                adj[v].push_back(u);
            }
            if (any_of(adj + 1, adj + n + 1, [](const auto& row){ return row.empty(); })) {
                output << -1 << "\n";
                continue;
            }
            maximum_matching();
            vector<pair<int,int>> answer;
            for(int u=1;u<=n;u++){
                if(match[u]==0) answer.push_back(make_pair(u,adj[u][0]));
                else if(u<match[u]) answer.push_back(make_pair(u,match[u]));
            }
            output<<answer.size()<<'\n';
            for(const auto &edge:answer){
                output<<edge.first<<' '<<edge.second<<'\n';
            }
        }
        return;
    }
};

}
