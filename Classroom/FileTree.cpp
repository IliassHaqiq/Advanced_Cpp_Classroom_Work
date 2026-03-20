#include <iostream>
#include <vector>
#include <queue>
#include <fstream>
#include <chrono>
#include <string>

using namespace std;

class Tree
{
    private: 
        string value;
        vector<Tree*> children;
        static const int MAX_CHILDREN = 2;
        
    public:
        Tree(const string& val) : value(val) {}
        
        size_t getChildrenCount() const 
        {
            return children.size();
        }
        
        static int getMaxChildren() 
        {
            return MAX_CHILDREN;
        }
        
        void Add_Children(Tree* child) 
        {
            if (children.size() < MAX_CHILDREN) 
            {
                children.push_back(child);
            }
        }
        void Insert_One(const string& newValue) 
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
        void BFS() const 
        {
            queue<const Tree*> q;
            q.push(this);
            while (!q.empty()) 
            {
                const Tree* current = q.front();
                q.pop();
                //cout << current->value << " ";
                for (const auto child : current->children) 
                {
                    q.push(child);
                }
            }
        }
        
        int Count_Nodes() const 
        {
            int count = 1;
            for (const auto child : children) 
            {
                count += child->Count_Nodes();
            }
            return count;
        }
        
        int Height() const 
        {
            if (children.empty()) return 1;
            int maxHeight = 0;
            for (const auto child : children) 
            {
                maxHeight = max(maxHeight, child->Height());
            }
            return 1 + maxHeight;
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


Tree* Load_Tree_From_File(const string& filename) 
{
    ifstream inputFile(filename);
    if (!inputFile) 
    {
        cerr << "Erreur : Impossible d'ouvrir le fichier " << filename << endl;
        return nullptr;
    }
    
    string firstValue;
    if (!(inputFile >> firstValue)) 
    {
        cerr << "Erreur : Fichier vide" << endl;
        return nullptr;
    }
    
    Tree* root = new Tree(firstValue);
    queue<Tree*> q;
    q.push(root);
    int count = 1;
    
    string value;
    while (inputFile >> value) 
    {
        while (!q.empty() && q.front()->getChildrenCount() >= Tree::getMaxChildren()) 
        {
            q.pop();
        }
        
        if (q.empty()) break;
        
        Tree* newChild = new Tree(value);
        q.front()->Add_Children(newChild);
        q.push(newChild);
        count++;
    }
    
    inputFile.close();
    cout << "Arbre chargé : " << count << " noeuds depuis " << filename << endl;
    
    return root;
}

int main()
{
    Tree* root = Load_Tree_From_File("input.txt");
    
    if (!root) {
        return 1;
    }
    cout << "Nombre total de noeuds : " << root->Count_Nodes() << endl;
    cout << "Hauteur de l'arbre : " << root->Height() << endl;
    cout << "\nParcours en largeur: ";
    
    auto start = chrono::high_resolution_clock::now();
    root->BFS();
    auto end = chrono::high_resolution_clock::now();
    
    auto duration_micro = chrono::duration_cast<chrono::microseconds>(end - start).count();
    auto duration_nano = chrono::duration_cast<chrono::nanoseconds>(end - start).count();
    
    cout << "\n\nPERFORMANCE" << endl;
    cout << "Temps du parcours en largeur : " << duration_micro << " microsecondes";
    cout << " (" << duration_nano << " nanosecondes)" << endl;
    
    delete root;
    
    return 0;
}