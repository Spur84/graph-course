#pragma once
#include "common.hpp"
namespace course::detail {
using namespace std;
class XorSpanningTree {
    int n;
    long long answer;
    public:
    void execute(std::istream& input, std::ostream& output) {
        input>>n;
        vector<int> t(n),b(n);
        for(int i=0;i<n;i++){
            input>>t[i]>>b[i];
        }
        vector<int> best(n,-1);//best[i]表示顶点i到当前生成树的最大边权
        vector<int> visited(n,false);
        best[0]=0;
        for(int k=0;k<n;k++){
            int u=-1;
            for(int i=0;i<n;i++){
                if(!visited[i] && (u==-1 || best[i]>=best[u])){
                    u=i;
                }
            }
            visited[u]=true;
            answer+=best[u];
            for(int i=0;i<n;i++){
                if(!visited[i]){
                    best[i]=max(best[i],min(t[u]^b[i],b[u]^t[i]));
                }
            }
        }
        output<<answer<<'\n';
        return;
    }
};

}
