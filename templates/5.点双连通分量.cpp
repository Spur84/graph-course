#include<iostream>
#include<vector>
#include<algorithm>
#include<stack>
using namespace std;
const int MAXN=5e5+5;
vector<int> adj[MAXN];
vector<vector<int>> bcc;
stack<int> stk;
int dfn[MAXN],low[MAXN],timer;
void tarjan(int u,int p){
    dfn[u]=low[u]=++timer;
    stk.push(u);
    int child=0;
    for(int v:adj[u]){
        if(v==p) continue;
        if(!dfn[v]){
            child++;
            tarjan(v,u);
            low[u]=min(low[u],low[v]);
            if(low[v]>=dfn[u]){
                vector<int> cur;
                while(true){
                    int x=stk.top();
                    stk.pop();
                    cur.push_back(x);
                    if(x==v) break;
                }
                cur.push_back(u);
                bcc.push_back(cur);
            }
        }else{
            low[u]=min(low[u],dfn[v]);
        }
    }
    if(p==0 && child==0){
        bcc.push_back({u});
        stk.pop();
    }else if(p==0){
        stk.pop();
    }
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,m;
    cin>>n>>m;
    for(int i=0;i<m;i++){
        int u,v;
        cin>>u>>v;
        if(u==v) continue;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    for(int i=1;i<=n;i++){
        if(!dfn[i]){
            tarjan(i,0);
        }
    }
    cout<<bcc.size()<<"\n";
    for(const auto& comp:bcc){
        cout<<comp.size();
        for(int node:comp){
            cout<<" "<<node;
        }cout<<"\n";
    }
    return 0;
}