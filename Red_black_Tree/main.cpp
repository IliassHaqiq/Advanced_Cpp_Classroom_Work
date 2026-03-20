#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <unordered_set>
#include <map>
#include <string>
#include <cstdlib>
#include <ctime>

// Commentez ces lignes une par une pour identifier le problème
#include "Tree.h"
#include "RedBlackTree.h"
#include "Clock.h"

using namespace std;

int main()
{
    // Simple check to ensure includes and build are correct
    cout << "Performance benchmark started." << endl;

    const size_t COUNT = 1000000; // number of elements to test

    srand(static_cast<unsigned>(time(nullptr)));
    Clock monClock;

    ifstream inputFile("input.txt");
    if (!inputFile.is_open())
    {
        cout << "Unable to open input file 'input.txt'." << endl;
        return 1;
    }

    vector<string> words;
    words.reserve(COUNT);

    string word;
    while (words.size() < COUNT && (inputFile >> word))
        words.push_back(word);

    inputFile.close();

    if (words.empty())
    {
        cout << "Input file is empty or could not be read." << endl;
        return 1;
    }
    vector<int> keys;
    keys.reserve(words.size());
    for (size_t i = 0; i < words.size(); ++i)
        keys.push_back(rand() % 1000001); // integer keys in range [0, 1_000_000]

    size_t realCount = words.size();
    int testKey = keys[realCount / 2];
    int delKey  = keys[realCount / 3];
    cout << "\n====================================================";
    cout << "\n TEST 1 : Custom red-black tree (RougeNoirArbre<int>)";
    cout << "\n====================================================";

    RougeNoirArbre<int> monArbreRB;

    cout << "\n-- Insertion into red-black tree ---------------------";
    monClock.startTimer();
    for (int k : keys) monArbreRB.insertValue(k);
    monClock.stopTimer();
    cout << monClock.display("\nInsertion time (RB tree)        : ", 3);

    cout << "\n-- Search in red-black tree -------------------------";
    monClock.startTimer();
    monArbreRB.search(monArbreRB.getRoot(), testKey);
    monClock.stopTimer();
    cout << monClock.display("\nSearch time (RB tree)           : ", 3);

    cout << "\n-- Deletion in red-black tree -----------------------";
    monClock.startTimer();
    monArbreRB.removeNode(monArbreRB.search(monArbreRB.getRoot(), delKey));
    monClock.stopTimer();
    cout << monClock.display("\nDeletion time (RB tree)         : ", 3);

    cout << "\n\n====================================================";
    cout << "\n TEST 2 : std::set<int>";
    cout << "\n====================================================";

    set<int> stl_set;

    cout << "\n-- Insertion into std::set ---------------------------";
    monClock.startTimer();
    for (int k : keys) stl_set.insert(k);
    monClock.stopTimer();
    cout << monClock.display("\nInsertion time (std::set)       : ", 3);

    cout << "\n-- Search in std::set -------------------------------";
    monClock.startTimer();
    stl_set.find(testKey);
    monClock.stopTimer();
    cout << monClock.display("\nSearch time (std::set)          : ", 3);

    cout << "\n-- Deletion in std::set -----------------------------";
    monClock.startTimer();
    stl_set.erase(delKey);
    monClock.stopTimer();
    cout << monClock.display("\nDeletion time (std::set)        : ", 3);

    cout << "\n\n====================================================";
    cout << "\n TEST 3 : std::unordered_set<int>";
    cout << "\n====================================================";

    unordered_set<int> u_set;

    cout << "\n-- Insertion into std::unordered_set ----------------";
    monClock.startTimer();
    for (int k : keys) u_set.insert(k);
    monClock.stopTimer();
    cout << monClock.display("\nInsertion time (unordered_set)  : ", 3);

    cout << "\n-- Search in std::unordered_set ---------------------";
    monClock.startTimer();
    u_set.find(testKey);
    monClock.stopTimer();
    cout << monClock.display("\nSearch time (unordered_set)     : ", 3);

    cout << "\n-- Deletion in std::unordered_set -------------------";
    monClock.startTimer();
    u_set.erase(delKey);
    monClock.stopTimer();
    cout << monClock.display("\nDeletion time (unordered_set)   : ", 3);

    // -----------------------
    // TEST 4 : std::map<int,string>
    // -----------------------
    cout << "\n\n====================================================";
    cout << "\n TEST 4 : std::map<int, std::string>";
    cout << "\n====================================================";

    map<int,string> mp;

    cout << "\n-- Insertion into std::map (key -> word) -----------";
    monClock.startTimer();
    for (size_t i = 0; i < realCount; ++i)
        mp.emplace(keys[i], words[i]);
    monClock.stopTimer();
    cout << monClock.display("\nInsertion time (std::map)       : ", 3);

    cout << "\n-- Search in std::map -------------------------------";
    monClock.startTimer();
    mp.find(testKey);
    monClock.stopTimer();
    cout << monClock.display("\nSearch time (std::map)          : ", 3);

    cout << "\n-- Deletion in std::map -----------------------------";
    monClock.startTimer();
    mp.erase(delKey);
    monClock.stopTimer();
    cout << monClock.display("\nDeletion time (std::map)        : ", 3);

    
    cout << "\n\n====================================================";
    cout << "\n TEST 5 : Custom BST (Arbre<std::string>)";
    cout << "\n====================================================";

    Arbre<string> monArbreStr;

    cout << "\n-- Insertion into custom BST ------------------------";
    monClock.startTimer();
    for (size_t i = 0; i < realCount; ++i)
        monArbreStr.insert(keys[i], words[i]);
    monClock.stopTimer();
    cout << monClock.display("\nInsertion time (custom BST)     : ", 3);

    cout << "\n-- Search in custom BST -----------------------------";
    monClock.startTimer();
    Node<string>* nFound = monArbreStr.find(testKey);
    monClock.stopTimer();
    cout << monClock.display("\nSearch time (custom BST)        : ", 3);
    if (nFound)
        cout << "\nKey found, associated value     : " << nFound->getData();
    else
        cout << "\nKey not found in custom BST.";

    cout << "\n-- Deletion in custom BST ---------------------------";
    monClock.startTimer();
    monArbreStr.remove(delKey);
    monClock.stopTimer();
    cout << monClock.display("\nDeletion time (custom BST)      : ", 3);

    cout << "\n\n===== END OF PERFORMANCE TEST (" << realCount << " elements) =====\n";
    return 0;
}