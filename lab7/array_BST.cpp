#include<iostream>
#include<vector>
#include<stack>
using namespace std;

class NODE{
    public:
        int val,cnt,size,height;

        //用array存储孩子一直无法正确设置左右孩子为什么？？？？
        vector<int> child;

        NODE(int val=-1):val(val),cnt(1),size(1),height(1),child{-1,-1}{}

        static int get_size(int idx,vector<NODE> &pool){
            if(idx==-1) return 0;
            return pool[idx].size;
        }

        static int get_height(int idx,vector<NODE> &pool){
            if(idx==-1) return 0;
            return pool[idx].height;
        }

        static void update(int idx,vector<NODE> &pool){
            if(idx!=-1){
                pool[idx].size=1+get_size(pool[idx].child[0],pool)+get_size(pool[idx].child[1],pool);
                pool[idx].height=1+max(get_height(pool[idx].child[0],pool),get_height(pool[idx].child[1],pool));
            }
        }
};

class BST{
    private:
    //pool用于存储节点，他存储的节点可能是树中的节点，也可能是被删除的节点
    //被删除时我们只是简单的改变连接关系，并没有真正的delete，并把标号加入到idx中
    //这样可以节省vector push_back与 delete的时间
        vector<NODE> pool;
        int ROOT=-1;
        stack<int> idx;

    //newnode分配一个索引，并在pool中创建一个节点pool的索引与分配的索引相同
        int newnode(int val){
            if(idx.empty()){
                pool.emplace_back(val);
                return pool.size()-1;
            }
            else{
                int temp=idx.top();
                idx.pop();
                pool[temp]=NODE(val);
                return temp;
            }
        }
    //free回收一个索引，并把该索引对应的节点标记为可用，不实际从pool中删除
        void free(int x){
            if(x!=-1)
                idx.push(x);
        }

        void mid_print(int root){
            if(root==-1)    return;
            mid_print(pool[root].child[0]);
            for(int i=0;i<pool[root].cnt;i++){
                cout<<pool[root].val<<" ";
            }
            mid_print(pool[root].child[1]);
        }

        void insert(int &root,int val){
            if(root==-1){
                root=newnode(val);
                return;
            }
            if(val<pool[root].val){
                insert(pool[root].child[0],val);
            }
            else if(val>pool[root].val){
                insert(pool[root].child[1],val);
            }
            else{
                pool[root].cnt++;
            }
            NODE::update(root,pool);
        }

        int find_next(int root){
            int temp=pool[root].child[1];
            while(pool[temp].child[0]!=-1){
                temp=pool[temp].child[0];
            }
            return temp;
        }

        bool del(int &root,int val){
            if(root==-1)   return false;
            if(val<pool[root].val){
                auto flag=del(pool[root].child[0],val);
                NODE::update(root,pool);
                return flag;
            }
            else if(val>pool[root].val){
                auto flag=del(pool[root].child[1],val);
                NODE::update(root,pool);
                return flag;
            }
            else{
               if(pool[root].cnt>1){
                    pool[root].cnt--;
               }
               else{
                    if(pool[root].child[0]==-1){
                        int temp=pool[root].child[1];
                        free(root);
                        root=temp;
                    }
                    else if(pool[root].child[1]==-1){
                        int temp=pool[root].child[0];
                        free(root);
                        root=temp;
                    }
                    else{
                        int temp=find_next(root);
                        pool[root].val=pool[temp].val;
                        pool[root].cnt=pool[temp].cnt;
                        //temp节点次数设置为1，方便下面调用del删除temp节点
                        pool[temp].cnt=1;
                        del(pool[root].child[1],pool[root].val);
                    }
               }
           }
           NODE::update(root,pool);
           return true;
        }

        int total(int root){
            if(root==-1)   return 0;
            return 1+total(pool[root].child[0])+total(pool[root].child[1])+NODE::get_size(pool[root].child[0],pool)+NODE::get_size(pool[root].child[1],pool);
        }

    public:
        void mid_print(){
            mid_print(ROOT);
        }

        double aver(){
            //避免除零错误
            if(ROOT==-1)
                return 0;
            return (double)total(ROOT)/NODE::get_size(ROOT,pool);
        }

        void insert(int val){
            insert(ROOT,val);
        }

        void del(int val){
            auto flag=del(ROOT,val);
            if(!flag){
                cout<<"无"<<val;
            }
        }

        BST(const vector<int> &a){
            for(auto i:a){
                insert(i);
            }
        }

        BST()=default;
};

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    vector<int> a;
    int num;
    while(cin>>num){
        a.push_back(num);
        if(cin.peek()=='\n')  break;
    }
    cin.ignore();
    BST tree(a);
    int ope;
    while(cin>>ope){
        if(ope==1){
            tree.mid_print();
            cout<<endl;
        }
        else if(ope==3){
            int num;
            cin>>num;
            tree.del(num);
            tree.mid_print();
            cout<<endl;
        }
        else{
            cout<<tree.aver()<<endl;
        }
    }
}