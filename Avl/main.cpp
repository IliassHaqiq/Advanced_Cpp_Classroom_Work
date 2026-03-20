#include <iostream>
#include <chrono>
#include <random>
#include <algorithm>
#include "avlTree.h"

using namespace std;

void printTreeInOrder(Node<int>* node)
{
    if (!node) return;
    printTreeInOrder(node->getFilsGauche());
    cout << node->getValeur() << " ";
    printTreeInOrder(node->getFilsDroite());
}

void printTreeStructure(Node<int>* node, int depth = 0)
{
    if (!node) return;

    printTreeStructure(node->getFilsDroite(), depth + 1);
    for (int i = 0; i < depth; i++)
        cout << "    ";
    cout << node->getValeur() << endl;
    printTreeStructure(node->getFilsGauche(), depth + 1);
}

void performanceTest()
{
    cout << "\n===== Performance Tests =====" << endl << endl;

    const int TEST_SIZE = 10000;
    vector<int> values(TEST_SIZE);
    for (int i = 0; i < TEST_SIZE; i++)
        values[i] = i + 1;

    // Shuffle for random insertion
    random_device rd;
    mt19937 gen(rd());
    shuffle(values.begin(), values.end(), gen);

    Tree<int> tree;

    // Test Insertion
    auto start = chrono::high_resolution_clock::now();
    for (int i = 0; i < TEST_SIZE; i++)
    {
        tree.insertInAvlTree(values[i]);
    }
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "Insertion of " << TEST_SIZE << " elements: " << duration.count() << " ms" << endl;

    // Test Search
    shuffle(values.begin(), values.end(), gen);
    start = chrono::high_resolution_clock::now();
    int foundCount = 0;
    for (int i = 0; i < TEST_SIZE; i++)
    {
        if (tree.valeurIsAlreadyExistInTree(values[i]))
            foundCount++;
    }
    end = chrono::high_resolution_clock::now();
    duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "Search of " << TEST_SIZE << " elements: " << duration.count() << " ms" << endl;
    cout << "Found: " << foundCount << " elements" << endl;

    // Test Deletion
    shuffle(values.begin(), values.end(), gen);
    start = chrono::high_resolution_clock::now();
    for (int i = 0; i < TEST_SIZE / 2; i++)
    {
        tree.removeFromAvlTree(values[i]);
    }
    end = chrono::high_resolution_clock::now();
    duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "Deletion of " << TEST_SIZE / 2 << " elements: " << duration.count() << " ms" << endl;

    // Verify remaining elements
    int remainingCount = 0;
    for (int i = TEST_SIZE / 2; i < TEST_SIZE; i++)
    {
        if (tree.valeurIsAlreadyExistInTree(values[i]))
            remainingCount++;
    }
    cout << "Remaining elements verified: " << remainingCount << " out of " << TEST_SIZE / 2 << endl;

    cout << "\n===== Performance Tests Completed =====" << endl;
}

void stressTest()
{
    cout << "\n===== Stress Test (Sequential vs Random) =====" << endl << endl;

    const int STRESS_SIZE = 5000;

    // Sequential Insertion Test
    Tree<int> seqTree;
    auto start = chrono::high_resolution_clock::now();
    for (int i = 1; i <= STRESS_SIZE; i++)
    {
        seqTree.insertInAvlTree(i);
    }
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "Sequential insertion of " << STRESS_SIZE << " elements: " << duration.count() << " ms" << endl;

    // Random Insertion Test
    vector<int> randomValues(STRESS_SIZE);
    for (int i = 0; i < STRESS_SIZE; i++)
        randomValues[i] = i + 1;

    random_device rd;
    mt19937 gen(rd());
    shuffle(randomValues.begin(), randomValues.end(), gen);

    Tree<int> randomTree;
    start = chrono::high_resolution_clock::now();
    for (int i = 0; i < STRESS_SIZE; i++)
    {
        randomTree.insertInAvlTree(randomValues[i]);
    }
    end = chrono::high_resolution_clock::now();
    duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "Random insertion of " << STRESS_SIZE << " elements: " << duration.count() << " ms" << endl;

    cout << "\n===== Stress Test Completed =====" << endl;
}

int main()
{
    cout << "===== Simple Test: Insert 1 to 20 =====" << endl << endl;

    Tree<int> tree;
    int values[] = {10, 15, 5, 18, 3, 7, 12, 20, 1, 17, 9, 14, 6, 19, 2, 8, 13, 4, 16, 11};

    for (int i = 0; i < 20; i++)
    {
        cout << values[i] << " ";
        tree.insertInAvlTree(values[i]);
    }

    cout << endl << endl;
    cout << "Tree (In-Order Traversal): ";
    printTreeInOrder(tree.getRootOfTree());
    cout << endl << endl;

    cout << "Tree Structure Visualization:" << endl;
    printTreeStructure(tree.getRootOfTree());

    cout << endl << "===== Test Completed =====" << endl;

    // Run performance tests
    performanceTest();
    stressTest();

    return 0;
}