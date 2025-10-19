#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
class node{
    public:
        int val,height;
        int cnt,size;//cnt方便删除，size方便递归计算树的总深度
        node *left,*right;

        // 辅助静态方法,安全处理空节点
        static int get_height(node* n) {
            return n ? n->height : 0;
        }

        static int get_size(node* n) {
            return n ? n->size : 0;
        }

        //用静态方法可以通过类名访问，在其中传入节点
        //这样在BST编写中就不必每次都判断节点是否为空
        static void update(node* root){
            if(root){
                root->height=1+max(get_height(root->left),get_height(root->right));
                root->size=1+get_size(root->left)+get_size(root->right);
            }
        }

        node(int val):val(val),height(1),cnt(1),size(1),left(nullptr),right(nullptr){}

};

class BST{
    private:
        node *ROOT=nullptr;

        void insert(node* &root,int val){
            if(!root){
                root=new node(val);
                return;
            }   
            if(val<root->val){
                insert(root->left,val);
            }
            else if(val>root->val){
                insert(root->right,val);
            }
            else{
                root->cnt++;
                root->size++;
            }
            node::update(root);
        }

        //找到直接后继
        node* find_next(node* root){
            root=root->right;
            while(root->left){
                root=root->left;
            }
            return root;
        }

        bool del(node* &root,int val){
            if(!root)   return false;
             
            if(val<root->val){
                auto flag=del(root->left,val);
                node::update(root);
                return flag;
            }

            else if(val>root->val){
                auto flag=del(root->right,val);
                node::update(root);
                return flag;
            }

            else{

                if(root->cnt>1){
                    root->cnt--;
                }

                else{

                    if(!root->left&&!root->right){
                        delete root;
                        root=nullptr;//防止悬空指针！！
                    }

                    else{
                        if(!root->left){
                            node* temp=root->right;
                            delete root;
                            root=temp;
                        }

                        else if(!root->right){
                            node* temp=root->left;
                            delete root;
                            root=temp;
                        }

                        else{
                            node *temp=find_next(root);
                            root->val=temp->val,root->cnt=temp->cnt;
                            //temp节点次数设置为1，方便下面调用del删除temp节点
                            temp->cnt=1;
                            del(root->right,root->val);
                        }
                    }
               }
               node::update(root);
               return true;
            }
        }
        
        void mid_print(node* root){
            if(!root)   return;
            mid_print(root->left);
            for(int i=0;i<root->cnt;i++){
                cout<<root->val<<" ";
            }
            mid_print(root->right);
        }
         
        int total(node*root){
            if(!root)   return 0;
            return 1+total(root->left)+total(root->right)+node::get_size(root->left)+node::get_size(root->right);
        }

    public:

        void insert(int val){
            insert(ROOT,val);
        }

        void del(int val){
            auto flag=del(ROOT,val);
            if(!flag){
                cout<<"无"<<val;
            }
        }

        void mid_print(){
            mid_print(ROOT);
        }

        double aver(){
            //避免除零错误
            if(!ROOT)
                return 0;
            return (double)total(ROOT)/node::get_size(ROOT);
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
        else if(ope==2){
            cout<<tree.aver()<<endl;
        }
        else{
            int val;
            cin>>val;
            tree.del(val);
            cout<<endl;
        }
    }
}