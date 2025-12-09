#include <iostream>
#include <vector>
#include <cstring>
using namespace std;
int n,m,c,color[4006];
vector<int>w[4006];
int main(){
    freopen("tmp.txt","r",stdin);
    int max_c=0;
    cin>>n>>m>>c;
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        w[u].push_back(v);
        w[v].push_back(u);
    }
    for(int i=0;i<n;i++){
        cin>>color[i];
        max_c=max(max_c,color[i]);
    }
    cout<<"颜色数量: "<<max_c+1<<endl;
    for(int i=1;i<=n;i++){
        for(int j=0;j<w[i].size();j++){
            if(color[i]==color[w[i][j]]){
                cout<<"Wrong Answer"<<endl;
                return 0;
            }
        }
    }
    cout<<"Accepted"<<endl;
    return 0;
}