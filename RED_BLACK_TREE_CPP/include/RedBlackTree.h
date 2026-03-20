#include <iostream>
#include "RedBlackNode.h"


template <typename T>
class RedBlackTree
{
    private:
        RedBlackNode<T>* root;
    public:
        RedBlackTree() : root(nullptr) {}
        ~RedBlackTree()
        {
            delete root;
            root = nullptr;
        }
        
};