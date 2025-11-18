#include<iostream>
#include<vector>
#include<deque>
using namespace std;

int dir[4][2]={{1,0},{0,1},{-1,0},{0,-1}};
bool flag=false;
deque<pair<int,int>> s;
int m,n;
vector<vector<int>> a;
vector<vector<int>> visited;
void dfs(int x,int y){
    if(x < 1 || x > m || y < 1 || y > n) return;
    if(a[x][y]==1||visited[x][y])  return;

    if(x==m&&y==n){
        flag=true;
        s.push_back({x,y});
        while(!s.empty()){
            auto t=s.front();
            s.pop_front();
            cout<<"("<<t.first<<","<<t.second<<") ";
        }
        return;
    }

    s.push_back({x,y});
    visited[x][y]=1;
    for(int i=0;i<4;i++){
        int nx=x+dir[i][0];
        int ny=y+dir[i][1];
        dfs(nx,ny);
        //由于只用找到1条，flag变true后直接返回
        if(flag)   return;
    }
    //执行到这里就代表向四个方向都试过了走不通，该点不能走
    s.pop_back();
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>m>>n;
    a.resize(m+2,vector<int>(n+2,1));
    visited.resize(m+2,vector<int>(n+2,0));
    for(int i=1;i<=m;i++){
        for(int j=1;j<=n;j++){
            cin>>a[i][j];
        }
    }
    int begin_x,begin_y;
    cin>>begin_x>>begin_y;
    dfs(begin_x,begin_y);
    if(!flag)
    cout<<"没有路径"<<endl;
}