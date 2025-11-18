#  数据结构与算法实验报告
### 计算机2401 王豪源 2244113131
## 实验一：背包问题的求解
### 1.问题描述
假设有一个能装入总体积为T的背包和n件体积分别为w1,w2,…wn的物品，能否从
n件物品中挑选若干件恰好装满背包，即使w1+w2+…+wm=T，要求找出所有满足上述条件的解。

例如：当T=10，各件物品的体积{1,8,4,3,5,2}时，可找到下列4组解：

(1,4,3,2)

(1,4,5)

(8,2)

(3,5,2)。

### 2.问题分析
本文题是背包问题，可以使用动态规划的方法进行求解。定义一个二维数组dp，其中dp[i][j]表示前i件物品能否凑出体积j。状态转移方程如下：
$$dp[i][j]=dp[i-1][j] \ or \ dp[i-1][j-w[i]]$$
即对于第i件物品，可以选择不选它，那么就看前i-1件物品能否凑出体积j；也可以选择选它，那么就看前i-1件物品能否凑出体积j-w[i]。初始条件为dp[0][0]=1，表示不选任何物品时可以凑出体积0。最终我们需要判断dp[n][T]是否为1，如果是1则表示可以凑出体积T，否则不能。

输出所有解，可以通过回溯的方法实现。从dp[n][T]开始，如果dp[i][j]是由dp[i-1][j]转移过来的，则表示第i件物品没有被选中，继续向上回溯；如果dp[i][j]是由dp[i-1][j-w[i]]转移过来的，则表示第i件物品被选中，将其加入当前解中，然后继续向上回溯，直到回溯到dp[0][0]。

### 3.求解算法
1. 初始化一个二维数组dp，大小为(n+1) x (T+1)，并将dp[i][0]设为1，表示不选任何物品时可以凑出体积0。
2. 遍历每件物品i，从1到n，对于每个物品，遍历体积j，从T到w[i]，更新dp[i][j]的值。
3. 定义一个递归函数find_solution，用于回溯找到所有解。
4. 在主函数中调用find_solution函数，传入dp数组、物品体积数组、物品数量n和目标体积T。
5. 输出所有找到的解。

### 4.核心代码

```cpp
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
```

### 5.算法分析与心得
该算法的时间复杂度为O(n*T)，其中n为物品数量，T为背包容量。空间复杂度同样为O(n*T)，用于存储dp数组。通过动态规划和回溯的方法，我们能够有效地找到所有满足条件的解。在实现过程中，理解状态转移方程和回溯过程是关键。通过这次实验，我加深了对动态规划和回溯算法的理解，并提升了编程能力。

## 实验五：约瑟夫环问题仿真
### 1.问题描述

设编号为1，2，…，n(n>0)个人按顺时针方向围坐一圈，每人持有一
个正整数密码。开始时任意给出一个报数上限m，从第一个人开始顺时针
方向自1起顺序报数，报到m时停止报数，报m的人出列，将他的密码作为
新的m值，从他在顺时针方向上的下一个人起重新自1报数；如此下去直
到所有人全部出列为止。

### 2.问题分析
该问题可以使用链表来模拟约瑟夫环的过程。每个人可以看作链表中的一个节点，节点中存储该人的编号和密码。通过不断地移动指针和删除节点来实现报数和出列的过程。在出列更新密码的时候，可以根据当前的剩余人数，对新的密码进行取模操作，以确保报数不会超过当前剩余人数。加快报数过程。

### 3.求解算法
模拟约瑟夫环的过程，使用链表存储每个人的信息。初始化链表后，从第一个人开始报数，每次报到m时，将该节点删除，并将其密码作为新的m值。继续从下一个节点开始报数，直到链表中只剩下一个节点为止。输出每个出列的人的编号。

### 4.核心代码
```cpp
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
```
### 5.算法分析与心得
该算法的时间复杂度为O(n^2)，其中n为人数。每次出列操作需要遍历链表，最坏情况下需要遍历n次。空间复杂度为O(n)，用于存储链表中的节点。通过链表的灵活性，我们能够方便地进行节点的删除和插入操作。在实现过程中，理解链表的迭代器操作和删除节点的返回值是关键。通过这次实验，我加深了对链表数据结构的理解，并提升了模拟复杂问题的能力。

### 实验七：二叉排序树与平衡二叉树的实现（*）
### 1.问题描述
分别采用二叉链表和顺序表作存储结构，实现对二叉排序树与平衡
二叉树的操作。

* 基本要求

#### (1)用二叉链表作存储结构实现二叉排序树。

* 以回车符(‘\n’)为输入结束标志，输入数列L，生成一棵二叉排序
树T；

* 对二叉排序树T作中序遍历，输出结果；

* 计算二叉排序树T查找成功的平均查找长度，输出结果；

* 输入元素x，查找二叉排序树T，若存在含x的结点，则删除该结
点，并作中序遍历(执行操作2)；否则，输出信息“无x”；

#### (2)用顺序表(一维数组)作存储结构----静态链表

* 以回车符(‘\n’)为输入结束标志，输入数列L，生成一棵二叉排序
树T；

* 对二叉排序树T作中序遍历，输出结果；

* 计算二叉排序树T查找成功的平均查找长度，输出结果；

* 输入元素x，查找二叉排序树T，若存在含x的结点，则删除该结
点，并作中序遍历(执行操作2)；否则，输出信息“无x”；

#### (3)用二叉链表作存储结构实平衡的二叉排序树。

* 用数列L，生成平衡的二叉排序树BT：当插入新元素之后，发现
当前的二叉排序树BT不是平衡的二叉排序树，则立即将它转换成新的平
衡的二叉排序树BT；

* 计算平衡的二叉排序树BT的平均查找长度，输出结果。

### 2.问题分析
对于普通二叉树的插入和删除操作，可以按照二叉排序树的定义进行实现。插入时，比较待插入元素与当前节点的值，决定向左子树还是右子树递归插入。删除时，需要考虑三种情况：删除叶子节点、删除只有一个子节点的节点以及删除有两个子节点的节点。对于有两个子节点的节点，可以找到其直接后继节点（右子树中最小的节点）来替代被删除节点的位置。然后将这个后续节点出现的次数设置为1，向他的方向递归删除。

关于平均查找长度，我采用递归的方法，函数total获得当前根节点的各个节点的深度之和，然后除以节点总数得到平均查找长度。要注意避免除零错误。

同时在删除或者插入时要涉及到向上递归，这可能涉及到空节点，因此我在node类中添加了静态方法get_height和get_size来安全地处理空节点的情况。

关于顺序表的实现，我使用了一个vector来模拟静态链表的行为。每个节点存储其值、计数、大小、高度以及左右孩子的索引。为了节省空间和时间，我使用了一个栈来管理可用的节点索引，当删除节点时，并不真正删除节点，而是将其索引放回栈中以供后续插入使用。

关于平衡树，我实现了AVL树的插入和删除操作。在每次插入或删除后，检查当前节点的平衡因子（bf），如果不平衡则进行相应的旋转操作（单旋转或双旋转）以恢复平衡。旋转操作后，更新节点的高度、大小和bf值。

### 3.求解算法
递归+模拟+栈

### 4.核心代码

#### 二叉链表的二叉排序树
```cpp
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
```
#### 顺序表的二叉排序树
```cpp
#include<iostream>
#include<vector>
#include<stack>
using namespace std;

class NODE{
    public:
        int val,cnt,size,height;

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
```
#### 二叉链表的平衡二叉排序树
```cpp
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
```
### 5.算法分析与心得
该算法的时间复杂度为O(log n)，其中n为节点数量。每次插入或删除操作都需要进行平衡检查和可能的旋转操作，最坏情况下需要遍历树的高度。空间复杂度为O(n)，用于存储树中的节点。通过AVL树的自平衡特性，我们能够确保树的高度始终保持在对数级别，从而保证了插入、删除和查找操作的高效性。在实现过程中，理解旋转操作和维护平衡因子的逻辑是关键。通过这次实验，我加深了对平衡二叉树数据结构的理解，并提升了处理复杂数据结构的能力。

## 实验十三：迷宫问题(*)
### 1.问题描述

迷宫实验是取自心理学的一个古典实验。在该实验中，把一只老鼠
从一个无顶大盒子的门放入，在盒中设置了许多墙，对行进方向形成了
多处阻挡。盒子仅有一个出口，在出口处放置一块奶酪，吸引老鼠在迷
宫中寻找道路以到达出口。对同一只老鼠重复进行上述实验，一直到老
鼠从入口到出口，而不走错一步。老鼠经多次试验终于得到它学习走迷
宫的路线。

迷宫由m行n列的二维数组设置，0表示无障碍，1表示有障碍。设入口
为（1，1），出口为（m，n），每次只能从一个无障碍单元移到周围四
个方向上任一无障碍单元。编程实现对任意设定的迷宫，求出一条从入
口到出口的通路，或得出没有通路的结论。
算法输入：代表迷宫入口的坐标
算法输出：穿过迷宫的结果。 算法要点：创建迷宫，试探法查找路。

### 2.问题分析
该问题可以使用深度优先搜索（DFS）算法来解决。我们可以从入口点开始，尝试向四个方向移动（上、下、左、右），如果移动到一个无障碍的单元格（值为0），则继续从该单元格进行搜索。如果到达出口点，则找到一条路径；如果无法继续前进，则回溯到上一个单元格，尝试其他方向。为了避免重复访问同一单元格，我们可以使用一个队列来记录当前路径，并在回溯时弹出最后一个单元格。

### 3.求解算法

1. 初始化一个二维数组表示迷宫，并读取迷宫数据。
2. 定义一个DFS函数，接受当前坐标作为参数。
3. 在DFS函数中，检查当前坐标是否越界或为障碍物或已访问过，如果是则返回。
4. 如果当前坐标是出口点，则输出路径并设置标志表示找到路径。
5. 否则，将当前坐标加入路径队列，并标记为已访问。
6. 递归调用DFS函数，尝试向四个方向移动。

### 4.核心代码
```cpp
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
```
### 5.算法分析与心得
该算法的时间复杂度为O(m*n)，其中m和n分别为迷宫的行数和列数。最坏情况下，我们可能需要访问迷宫中的每个单元格一次。空间复杂度为O(m*n)，用于存储访问状态和路径队列。通过深度优先搜索算法，我们能够有效地探索迷宫中的路径，并找到从入口到出口的通路。在实现过程中，理解递归和回溯的逻辑是关键。通过这次实验，我加深了对图搜索算法的理解，并提升了解决实际问题的能力。