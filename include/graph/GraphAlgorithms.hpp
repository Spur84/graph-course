#pragma once
#include "common.hpp"
namespace course {
using namespace std;
class GraphAlgorithms {
private:
    int n_,m_;
    struct Edge{
        int to;
        int id;
    };
    vector<vector<Edge>> adj;
    void dfscv(int u,int &timer,int in_edge,vector<int> &d,vector<int> &low,vector<int> &iscut) const{
        d[u]=low[u]=++timer;
        int child_cnt=0;
        for(int i=0;i<(int)adj[u].size();i++){
            int v=adj[u][i].to;
            int id=adj[u][i].id;
            if(id==in_edge)continue;
            if(!d[v]){
                child_cnt++;
                dfscv(v,timer,id,d,low,iscut);
                low[u]=min(low[u],low[v]);
                if(in_edge==-1 && child_cnt>=2){
                    iscut[u]=true;
                }else if(in_edge!=-1 && low[v]>=d[u]){
                    iscut[u]=true;
                }
            }else if(id!=in_edge){
                low[u]=min(low[u],d[v]);
            }
        }
    }
    bool dfsbpt(int u,vector<int> &visited,vector<int> &samepart) const{
        visited[u]=true;
        for(int i=0;i<(int)adj[u].size();i++){
            int v=adj[u][i].to;
            if(!visited[v]){
                samepart[v]=!samepart[u];
                if(!dfsbpt(v,visited,samepart))return false;
                
            }else if(samepart[u]==samepart[v])return false;
        }
        return true;
    }
public:
    GraphAlgorithms(
        int n,
        const vector<pair<int, int>>& edges
    ){
        n_=n;
        m_=edges.size();
        adj.resize(n+1);
        for(int i=0;i<m_;i++){
            int u=edges[i].first;
            int v=edges[i].second;
            adj[u].push_back({v,i});
            adj[v].push_back({u,i});

        }
    };

    vector<int> articulation_points() const{
        vector<int> d(n_+1,0);
        vector<int> low(n_+1,0);
        vector<int> iscut(n_+1,false);
        int timer=0;
        vector<int> ans;
        for(int i=1;i<=n_;i++){
            if(!d[i]){
                dfscv(i,timer,-1,d,low,iscut);
            }
        }
        for(int i=1;i<=n_;i++){
            if(iscut[i]){
                ans.push_back(i);
            }
        }
        return ans;
    };
    bool is_bipartite() const{
        vector<int> visited(n_+1,0);
        vector<int> samepart(n_+1,0);
        for(int i=1;i<=n_;i++){
            if(!visited[i]){
                samepart[i]=true;
                if(!dfsbpt(i,visited,samepart))return false;
            }
        }
        return true;
    };
    vector<int> euler_trail() const{
        if(m_==0)return{1};
        vector<int>deg(n_+1,0);
        vector<int>path;
        vector<int>stack;
        vector<bool>used(m_,false);
        vector<int>head_ptr(n_+1,0);
        for(int i=1;i<=n_;i++){
            deg[i]=adj[i].size();
        }
        int odd_cnt=0;
        int start_node=-1;
        for(int i=1;i<=n_;i++){
            if(start_node==-1 && deg[i]>0)start_node=i;
            if(deg[i]%2==1){
                odd_cnt++;
                start_node=i;
            }
        }
        if(odd_cnt!=0 && odd_cnt!=2)return{};
        stack.push_back(start_node);
        while(!stack.empty()){
            int u=stack.back();
            if(head_ptr[u]<adj[u].size()){
                int v=adj[u][head_ptr[u]].to;
                int id=adj[u][head_ptr[u]].id;
                head_ptr[u]++;
                if(!used[id]){
                    used[id]=true;
                    stack.push_back(v);
                }
            }else{
                path.push_back(u);
                stack.pop_back();
            }
        }
        if((int)path.size()!=m_+1)return {};
        reverse(path.begin(),path.end());
        return path;
    };
};

}
