#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <vector>
#include <algorithm>
using namespace std;

struct Node 
{
    string value;
    Node* left;
    Node* right;
    
    Node(const string& val) : value(val), left(nullptr), right(nullptr) {}
};

Node* Insert(Node* root, const string& val) 
{
    if (root == nullptr) {
        return new Node(val);
    }
    
    // Insertion itérative pour éviter le stack overflow
    Node* current = root;
    Node* parent = nullptr;
    
    while (current != nullptr) {
        parent = current;
        if (val < current->value) {
            current = current->left;
        } else if (val > current->value) {
            current = current->right;
        } else {
            return root; // Doublon, on ne l'insère pas
        }
    }
    
    // Créer le nouveau nœud et l'attacher au parent
    Node* newNode = new Node(val);
    if (val < parent->value) {
        parent->left = newNode;
    } else {
        parent->right = newNode;
    }
    
    return root;
}

bool Search(Node* root, const string& val) 
{
    if (root == nullptr)
        return false;
    
    if (root->value == val)
        return true;
    else if (val < root->value)
        return Search(root->left, val);
    else
        return Search(root->right, val);
}

//Parcours infixé
void InOrderTraversal(Node* root) 
{
    if (root != nullptr) {
        InOrderTraversal(root->left);
        //cout << root->value << endl;
        InOrderTraversal(root->right);
    }
}

int CountNodes(Node* root) {
    if (root == nullptr)
        return 0;
    return 1 + CountNodes(root->left) + CountNodes(root->right);
}

int Height(Node* root) {
    if (root == nullptr)
        return 0;
    return 1 + max(Height(root->left), Height(root->right));
}

void DeleteTree(Node* root) {
    if (root != nullptr) {
        DeleteTree(root->left);
        DeleteTree(root->right);
        delete root;
    }
}

Node* LoadFromFile(const string& filename) {
    ifstream file(filename);
    if (!file) {
        cerr << "Error: Unable to open file " << filename << endl;
        return nullptr;
    }
    
    // Lire tous les mots dans un vecteur
    vector<string> words;
    string word;
    while (file >> word) {
        words.push_back(word);
    }
    file.close();
    
    // Mélanger pour éviter l'arbre déséquilibré avec données séquentielles
    random_shuffle(words.begin(), words.end());
    
    // Insérer dans l'arbre
    Node* root = nullptr;  // Une seule déclaration
    for (const auto& w : words) {
        root = Insert(root, w);
    }
    
    cout << "Arbre chargés: " << words.size() << " les mots de " << filename << endl;
    return root;
}

int main()
{
    string filename = "input.txt";
    Node* root = LoadFromFile(filename);
    
    if (root == nullptr) 
    {
        return 1;
    }

    cout << "Nombre total d noeuds: " << CountNodes(root) << endl;
    cout << "Hauteur de l'arbre: " << Height(root) << endl;

    cout << "\nParcours infixé: " << endl;
    auto start = chrono::high_resolution_clock::now();
    InOrderTraversal(root);
    auto end = chrono::high_resolution_clock::now();
    
    auto duration_micro = chrono::duration_cast<chrono::microseconds>(end - start).count();
    auto duration_nano = chrono::duration_cast<chrono::nanoseconds>(end - start).count();
    
    cout << "\nPERFORMANCE" << endl;
    cout << "temps du parcours infixé: " << duration_micro << " microseconds";
    cout << " (" << duration_nano << " nanoseconds)" << endl;

    cout << "\nChercher une valeur" << endl;
    string searchWord;
    cout << "Entrer le mot à chercher: ";
    cin >> searchWord;

    if (Search(root, searchWord))
        cout << "Le mot \"" << searchWord << "\" existe" << endl;
    else
        cout << "Le mot \"" << searchWord << "\" n'existe pas." << endl;

    DeleteTree(root);
    return 0;
}