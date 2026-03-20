#include <iostream>
#include <vector>
#include <queue>

using namespace std;

class Tree
{
private: 
    int value;
    vector<Tree*> children;
    static const int MAX_CHILDREN = 2;
    
public:
    Tree(int val) : value(val) {}
    
    void Add_Children(Tree* child) 
    {
        children.push_back(child);
    }
    void Insert_One(int newValue) 
    {
        queue<Tree*> q;
        q.push(this);
        while (!q.empty()) 
        {
            Tree* current = q.front();
            q.pop();
            if (current->children.size() < MAX_CHILDREN) 
            {
                Tree* newChild = new Tree(newValue);
                current->Add_Children(newChild);
                return;
            }
            for (auto child : current->children) 
            {
                q.push(child);
            }
        }
    }
    
    void BFS() 
    {
        queue<Tree*> q;
        q.push(this);
        while (!q.empty()) {
            Tree* current = q.front();
            q.pop();
            cout << current->value << " ";
            for (auto child : current->children) 
            {
                q.push(child);
            }
        }
    }
    
    void delete_Tree() 
    {
        for (auto child : children) 
        {
            child->delete_Tree();
            delete child;
        }
        children.clear();
    }
    
    ~Tree() 
    {
        delete_Tree();
    }
};


Tree* CreateTree(const vector<int>& values) 
{
    if (values.empty()) return nullptr;
    Tree* root = new Tree(values[0]);
    for (size_t i = 1; i < values.size(); i++) 
    {
        root->Insert_One(values[i]);
    }
    
    return root;
}

int main()
{
    vector<int> values = {15, 14, 13, 12, 11, 10};
    Tree* root = CreateTree(values);
    
    if (root) {
        root->BFS();
        cout << endl;
        delete root;
    }
    
    return 0;
}