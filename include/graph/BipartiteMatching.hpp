#pragma once
#include "common.hpp"
namespace course::detail {
using namespace std;
class BipartiteMatching {
    static constexpr int MAXN =1e5+5;
    static constexpr int MAXM =1e5+5;
    static constexpr int MAXE =1e6+5;
    static constexpr int INF =1e9;
    int head[MAXN];//存储当前左边节点最新插入的一条边的编号
    int to_edge[MAXE];//存储边的右部节点
    int nxt[MAXE];//存储与第i条边同起点的下一条边
    int edge_cnt=0;
    int pairU[MAXN];//pairU[u]表示左部节点u匹配的右部节点
    int pairV[MAXN];//pairV[v]表示右部节点v匹配的左部节点
    int dist[MAXN];//dist[u]表示左部节点u到虚拟源点的距离(即其所在层数)
    int n,m,e;
    inline void add_edge(int u,int v){
        to_edge[++edge_cnt]=v;
        nxt[edge_cnt]=head[u];
        head[u]=edge_cnt;
    }
    bool bfs(){
        queue<int> q;
        for(int u=1;u<=n;u++){
            if(pairU[u]==0){
                dist[u]=0;
                q.push(u);
            }else{
                dist[u]=INF;
            }
        }
        dist[0]=INF;// 虚拟节点 0 代表所有【右部未匹配点】的汇聚地
        while(!q.empty()){
            int u=q.front();
            q.pop();
            if(dist[u]<dist[0]){
                for(int i=head[u];i;i=nxt[i]){
                    int v=to_edge[i];
                    if(dist[pairV[v]]==INF){
                        dist[pairV[v]]=dist[u]+1;
                        q.push(pairV[v]);
                    }
                }
            }
        }
        return dist[0]!=INF;
    }
    bool dfs(int u){
        if(u!=0){
            for(int i=head[u];i;i=nxt[i]){
                int v=to_edge[i];
                if(dist[pairV[v]]==dist[u]+1){
                    if(dfs(pairV[v])){
                        pairV[v]=u;
                        pairU[u]=v;
                        return true;
                    }
                }
            }
            dist[u]=INF;
            return false;
        }
        return true;
    }
    void solve(std::istream& input, std::ostream& output){
        input>>n>>m>>e;
        edge_cnt=0;
        for(int i=1;i<=n;i++){
            head[i]=0;
            pairU[i]=0;
        }
        for(int i=1;i<=m;i++){
            pairV[i]=0;
        }
        for(int i=0;i<e;i++){
            int u,v;
            input>>u>>v;
            add_edge(u,v);
        }
        int matching=0;
        while(bfs()){
            for(int u=1;u<=n;u++){
                if(pairU[u]==0 && dfs(u)){
                    matching++;
                }
            }
        }
        output<<matching<<"\n";
    }
    public:
    void execute(std::istream& input, std::ostream& output) {
    
    
        int T;
        input>>T;
        while(T--){
            solve(input, output);
        }
        return;
    }
};

}
