#include<iostream>
#include<vector>
using namespace std;
class node{
    public:
        int val,height;
        int cnt,size;
        int bf;
        node *left,*right;
        
        static int get_height(node* n) {
            return n ? n->height : 0;
        }

        static int get_size(node* n) {
            return n ? n->size : 0;
        }

        static void update(node* root){
            if(root){
                root->height=1+max(get_height(root->left),get_height(root->right));
                root->size=1+get_size(root->left)+get_size(root->right);
                root->bf=get_height(root->left)-get_height(root->right);
            }
        }   

        node(int val):val(val),height(1),cnt(1),size(1),bf(0),left(nullptr),right(nullptr){}
};
//每次插入删除都要检查是否平衡的，所以bf的平衡值不会超过2的
class AVL{
    private:
        node* ROOT=nullptr;

        void left_rot(node *&root){
            node *temp=root->right;
            root->right=temp->left;
            temp->left=root;
            //一定要先更新旋转节点的状态，在更新根节点状态，因为旋转节点在下
            node::update(root);
            node::update(temp);
            root=temp;
        }

        void right_rot(node *&root){
            node *temp=root->left;
            root->left=temp->right;
            temp->right=root;
            node::update(root);
            node::update(temp);
            root=temp;
        }

        void maintain(node *&root){
            if(!root)   return;
            if(root->bf==2){
                if(root->left->bf==1){
                    right_rot(root);
                }
                else if(root->left->bf==-1){
                    left_rot(root->left);
                    right_rot(root);
                }
            }
            else if(root->bf==-2){
                if(root->right->bf==-1){
                    left_rot(root);
                }
                else if(root->right->bf==1){
                    right_rot(root->right);
                    left_rot(root);
                }
            }
        }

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
            }
            node::update(root);
            maintain(root);
        }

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
                maintain(root);
                return flag;
            }

            else if(val>root->val){
                auto flag=del(root->right,val);
                node::update(root);
                maintain(root);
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
               maintain(root);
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

        AVL()=default;
        AVL(const vector<int> &a){
            for(auto i:a){
                insert(i);
            }
        }
};
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    vector<int> a;
    int num;
    while(cin>>num){
        a.push_back(num);
        if(cin.peek()=='\n')
            break;
    }
    cin.ignore();
    AVL tree(a);
    int ope;
    while(cin>>ope){
        if(ope==1){
            tree.mid_print();
            cout<<endl;
        }
        else if(ope==2){
            int num;
            cin>>num;
            tree.del(num);
            cout<<endl;
            tree.mid_print();
            cout<<endl;
        }
        else{
            cout<<tree.aver()<<endl;
        }
    }
}