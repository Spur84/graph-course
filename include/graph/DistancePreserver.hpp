#pragma once
#include "common.hpp"
namespace course::detail {
using namespace std;
class DistancePreserver {
    static constexpr int MAXN =5005;
    int n,m,q;
    vector<int> adj[MAXN];
    short D[MAXN][MAXN];//从i到j的最短距离
    void bfs(int start){
        for(int i=1;i<=n;i++){
            D[start][i]=-1;
        }
        D[start][start]=0;
        queue<int> Q;
        Q.push(start);
        while(!Q.empty()){
            int u=Q.front();
            Q.pop();
            for(int v:adj[u]){
                if(D[start][v]==-1){
                    D[start][v]=D[start][u]+1;
                    Q.push(v);
                }
            }
        }
    }
    bitset<MAXN> AB_valid[MAXN];
    bitset<MAXN> CA_valid[MAXN];
    int solve_type2(int a,int b,int c){
        vector<int> vecA,vecB,vecC;
        for(int v=1;v<=n;v++){
            if(D[a][v]==-1 || D[b][v]==-1 || D[c][v]==-1) continue;
            if(D[a][v]+D[v][b]==D[a][b] && D[a][v]+D[v][c]==D[a][c]){
                vecA.push_back(v);
            }
            if(D[b][v]+D[v][a]==D[b][a] && D[b][v]+D[v][c]==D[b][c]){
                vecB.push_back(v);
            }
            if(D[c][v]+D[v][a]==D[c][a] && D[c][v]+D[v][b]==D[c][b]){
                vecC.push_back(v);
            }
        }
        sort(vecA.begin(),vecA.end(),[&](int u,int v){
            return D[a][u]>D[a][v];
        });
        int szA=vecA.size();
        int szB=vecB.size();
        int szC=vecC.size();
        for(int j=0;j<szB;j++){
            AB_valid[j].reset();
        }
        for(int j=0;j<szC;j++){
            CA_valid[j].reset();
        }
        for(int i=0;i<szA;i++){
            int va=vecA[i];
            for(int j=0;j<szB;j++){
                int vb=vecB[j];
                if(D[va][vb]==D[a][b]-D[a][va]-D[vb][b]){
                    AB_valid[j].set(i);
                }
            }
            for(int k=0;k<szC;k++){
                int vc=vecC[k];
                if(D[va][vc]==D[a][c]-D[a][va]-D[vc][c]){
                    CA_valid[k].set(i);
                }
            }
        }
        int max_sum=-1;
        for(int j=0;j<szB;j++){
            int vb=vecB[j];
            for(int k=0;k<szC;k++){
                int vc=vecC[k];
                if(D[vb][vc]==D[b][c]-D[b][vb]-D[vc][c]){
                    bitset<MAXN> intersection=AB_valid[j]&CA_valid[k];
                    int first_idx=0;
                    while(first_idx<szA && !intersection[first_idx]) ++first_idx;
                    if(first_idx<szA){
                        int va=vecA[first_idx];
                        int cur_sum=D[a][va]+D[b][vb]+D[c][vc];
                        max_sum=max(max_sum,cur_sum);
                    }
                }
            }
        }
        return D[a][b]+D[b][c]+D[c][a]-max_sum;
    }
    public:
    void execute(std::istream& input, std::ostream& output) {
    
    
        input>>n>>m>>q;
        for(int i=0;i<m;i++){
            int u,v;
            input>>u>>v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        for(int i=1;i<=n;i++){
            bfs(i);
        }
        for(int i=0;i<q;i++){
            int type;
            input>>type;
            if(type==1){
                int u,v;
                input>>u>>v;
                output<<D[u][v]<<'\n';
            }else if(type==2){
                int a,b,c;
                input>>a>>b>>c;
                output<<solve_type2(a,b,c)<<'\n';
            }
        }
        return;
    }
};

}
