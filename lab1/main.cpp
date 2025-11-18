#include<iostream>
#include<vector>
#include<stack>
using namespace std;

vector<stack<int>> solution;   
stack<int> current;

void find_solution(const vector<vector<int>> &dp,const vector<int> &weight,int thing_rank,int volume){
    if(thing_rank==0||volume==0){
        solution.push_back(current);
        return;
    }
    if(dp[thing_rank-1][volume]){
        find_solution(dp,weight,thing_rank-1,volume);
    }
    if(volume>=weight[thing_rank]&&dp[thing_rank-1][volume-weight[thing_rank]]){
        current.push(weight[thing_rank]);
        find_solution(dp,weight,thing_rank-1,volume-weight[thing_rank]);
        current.pop();
    }
}

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int n,total_volume;
    cin>>n>>total_volume;
    vector<int> weight(n+1,0);

    for(int i=1;i<=n;i++){
        cin>>weight[i]; 
    }

    //dp[i][j]表示前i件物品能否凑出j的体积,不一定都选，能凑出就行
    vector<vector<int>> dp(n+1,vector<int>(total_volume+1,0));

    for(int i=0;i<=n;i++){
        dp[i][0]=1;
    }

    for(int i=1;i<=n;i++){
        //可以选这件物品也可以不选
        for(int j=total_volume;j>=weight[i];j--){
            dp[i][j]=dp[i][j]||dp[i-1][j]||dp[i-1][j-weight[i]];
        }
        //不能选当前物品
        for(int j=0;j<weight[i];j++){
            dp[i][j]=dp[i-1][j];
        }
    }

    find_solution(dp,weight,n,total_volume);

    if(solution.size()==0){
        cout<<"没有方案"<<endl;
    }
    else{
    for(auto &s:solution){
        while(!s.empty()){
            cout<<s.top()<<" ";
            s.pop();
        }
        cout<<endl;
    }
    }
}