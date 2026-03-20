#include <iostream>
#include <vector>
#include <random>
#include "Node.h"
#include "Clock.h"

using namespace std;

int main() 
{
    const int N = 10000; // Nombre d'éléments à tester
    vector<int> keys;
    
    // Générer des clés aléatoires
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1, 100000);
    
    for(int i = 0; i < N; i++) 
    {
        keys.push_back(dis(gen));
    }
    
    Node<int>* root = nullptr;
    
    // Test d'insertion
    cout << "=== TEST D'INSERTION ===" << endl;
    Clock insertClock;
    for(int i = 0; i < N; i++) 
    {
        if(root == nullptr) 
        {
            root = new Node<int>(keys[i], keys[i] * 10);
        }
        else 
        {
            root->insertNode(keys[i], keys[i] * 10);
        }
    }
    cout << "Temps d'insertion de " << N << " elements: " << insertClock.elapsed() << endl;
    
    // Test de recherche
    cout << "\n=== TEST DE RECHERCHE ===" << endl;
    Clock searchClock;
    int foundCount = 0;
    for(int i = 0; i < N; i++) 
    {
        Node<int>* found = root->search(keys[i]);
        if(found != nullptr) 
        {
            foundCount++;
        }
    }
    cout << "Temps de recherche de " << N << " elements: " << searchClock.elapsed() << endl;
    cout << "Elements trouves: " << foundCount << "/" << N << endl;
    
    // Test de suppression
    cout << "\n=== TEST DE SUPPRESSION ===" << endl;
    Clock deleteClock;
    for(int i = 0; i < N / 2; i++) 
    {
        root = root->deleteNode(keys[i]);
    }
    cout << "Temps de suppression de " << N/2 << " elements: " << deleteClock.elapsed() << endl;
    
    // Vérification après suppression
    cout << "\n=== VERIFICATION APRES SUPPRESSION ===" << endl;
    int remainingCount = 0;
    for(int i = N / 2; i < N; i++) 
    {
        if(root != nullptr && root->search(keys[i]) != nullptr) 
        {
            remainingCount++;
        }
    }
    cout << "Elements restants trouves: " << remainingCount << "/" << N/2 << endl;
    
    // Nettoyage
    delete root;
    
    return 0;
}
