#include<iostream>
#include<vector>
#include<deque>
using namespace std;
//只能包含两个方向，向右向下，不能包含向上向左，这两个方向实际上是穷举右方向，下方向之后，在return时的方向，否则无限递归死循环
int dir[2][2]={{1,0},{0,1}};
bool flag=false;
deque<pair<int,int>> s;
int m,n;
vector<vector<int>> a;
void dfs(int x,int y){
    if(a[x][y]==1)  return;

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
    for(int i=0;i<2;i++){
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
    for(int i=1;i<=m;i++){
        for(int j=1;j<=n;j++){
            cin>>a[i][j];
        }
    }
    dfs(1,1);
    if(!flag)
    cout<<"没有路径"<<endl;
}