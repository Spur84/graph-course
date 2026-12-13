#pragma once
#include "common.hpp"
namespace course::detail {
using namespace std;
class StrongComponents {
    static constexpr int MAXN =30005;
    vector<int> adj[MAXN];
    int stk[MAXN];
    int timer;
    int d[MAXN],low[MAXN];
    int in_stack[MAXN],top;
    int answer;
    void dfscc(int u){
        d[u]=low[u]=++timer;
        in_stack[u]=true;
        stk[++top]=u;
        for(int i=0;i<(int)adj[u].size();i++){
            int v=adj[u][i];
            if(d[v]==0){
                dfscc(v);
                low[u]=min(low[u],low[v]);
            }else if(in_stack[v]){
                low[u]=min(low[u],d[v]);
            }
        }
        if(low[u]==d[u]){
            int cnt=0;
            int v;
            do{
                v=stk[top--];
                in_stack[v]=false;
                cnt++;
            }while(v!=u);
            if(cnt>1){
                answer++;
            }
        }
    }
    public:
    void execute(std::istream& input, std::ostream& output) {
    
    
        int T;
        input>>T;
        while(T--){
            int n,m;
            input>>n>>m;
            answer=0;
            timer=0;
            top=0;
            for(int i=0;i<n;i++){
                stk[i]=0;
                in_stack[i]=0;
                d[i]=0;
                low[i]=0;
                adj[i].clear();
            }
            for(int i=0;i<m;i++){
                int a,b;
                input>>a>>b;
                adj[a].push_back(b);
            }
            for(int i=0;i<n;i++){
                if(d[i]==0){
                    dfscc(i);
                }
            }
            output<<answer<<'\n';
        }
        return;
    }
};

}
