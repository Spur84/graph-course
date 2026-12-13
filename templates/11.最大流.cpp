#include<iostream>
#include<vector>
#include<algorithm>
#include<queue>
using namespace std;
const int MAXN=105;
const int INF=1e9;
int n,m,s,t;
int cap[MAXN][MAXN];//剩余容量
int pre[MAXN];//bfs路径中每个顶点的前驱节点
vector<int> adj[MAXN];
bool bfs(){//寻找一条从s到t的增广路径
    for(int i=0;i<MAXN;i++){
        pre[i]=-1;
    }
    queue<int> q;
    q.push(s);
    pre[s]=s;
    while(!q.empty()){
        int u=q.front();
        q.pop();
        for(int i=0;i<(int)adj[u].size();i++){
            int v=adj[u][i];
            if(pre[v]==-1 && cap[u][v]>0){
                pre[v]=u;
                if(v==t){
                    return true;
                }
                q.push(v);
            }
        }
    }
    return false;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>m>>s>>t;
    for(int i=0;i<m;i++){   
        int u,v,c;
        cin>>u>>v>>c;
        cap[u][v]+=c;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    if(s==t){
        cout<<0<<"\n";
        return 0;
    }
    int ans=0;
    while(bfs()){
        int flow=INF;
        for(int v=t;v!=s;v=pre[v]){
            int u=pre[v];
            flow=min(flow,cap[u][v]);
        }
        for(int v=t;v!=s;v=pre[v]){
            int u=pre[v];
            cap[u][v]-=flow;
            cap[v][u]+=flow;
        }
        ans+=flow;
    }
    cout<<ans<<"\n";
    return 0;
}