#ifndef ARBRE_HPP_INCLUDED
#define ARBRE_HPP_INCLUDED

#include <queue>
#include "Node.h"

template<typename T>
class Arbre
{
private:
    Node<T>* root;

public:

    Arbre() : root(nullptr) {}

    ~Arbre() {
        delete root;
        root = nullptr;
    }

    // Breadth-first traversal (BFS) Parcours en largeur
    void breadthFirstTraversal() const
    {
        if (!root)
            return;

        std::queue<Node<T>*> q;
        q.push(root);

        while (!q.empty())
        {
            Node<T>* cur = q.front();
            q.pop();

            // Exemple d'utilisation :
            // std::cout << cur->getKey() << " ";

            if (cur->hasLeft())
                q.push(cur->getLeft());

            if (cur->hasRight())
                q.push(cur->getRight());
        }
    }

    // Insert a key/value pair into the BST
    int insert(int key, const T& value)
    {
        Node<T>* existing = find(key);

        if (existing)
        {
            existing->setData(value);
            return 1;
        }

        Node<T>* node = new Node<T>(key, value);

        if (!root)
        {
            root = node;
            return 1;
        }

        Node<T>* current = root;
        Node<T>* parent = nullptr;

        while (current)
        {
            parent = current;

            if (key < current->getKey())
                current = current->getLeft();
            else
                current = current->getRight();
        }

        if (key < parent->getKey())
            parent->attachLeft(node);
        else
            parent->attachRight(node);

        return 1;
    }

    // Search by key (uses Node::search)
    Node<T>* find(int key) const
    {
        if (!root)
            return nullptr;

        return root->search(key);
    }

    // Return the maximum node
    Node<T>* maxNode() const
    {
        if (!root)
            return nullptr;

        return root->findMax();
    }

    // Remove a node by key
    int remove(int key)
    {
        if (!root)
            return 0;

        if (!find(key))
            return 0;

        root = root->deleteNode(key);
        return 1;
    }
};




#endif // ARBRE_HPP_INCLUDED