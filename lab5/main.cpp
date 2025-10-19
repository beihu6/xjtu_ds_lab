#include<iostream>
#include<list>
#include<vector>

using namespace std;

class Joseph{
    private:
        list<pair<int,int>> circle;
    public:
        Joseph(const vector<int> &a){
            for(size_t i=1;i<=a.size();i++){
                circle.push_back({i,a[i-1]});
            }
        }

        void play(size_t k){
            auto it=circle.begin();

            while(circle.size()>1){

                for(size_t i=2;i<=k;i++){
                    it++;
                    //end返回尾后迭代器
                    if(it==circle.end()){
                        it=circle.begin();
                    }
                }

                cout<<it->first<<" ";
                k=it->second;
                it=circle.erase(it);
                //erase返回下一个迭代器，也就是下一个开始报数的人
                if(it==circle.end()){
                    it=circle.begin();
                }
                k=k%circle.size()==0 ? circle.size() : k%circle.size();
            }
            cout<<circle.begin()->first<<endl;
        }

};

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int n;
    cin>>n;
    vector<int> password;
    for(int i=0;i<n;i++){
        int data;
        cin>>data;
        password.push_back(data);
    }
    int k;
    cin>>k;
    Joseph game(password);
    game.play(k);
}