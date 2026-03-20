#include <iostream>

enum Color { RED, BLACK};
template <typename T>

class RedBlackNode
{
    private:
        Type value;
        Color color;
        RedBlackNode *left;
        RedBlackNode *right;
        RedBlackNode *parent;

    public:
    
        RedBlackNode(Type value) : value(value), color(RED), left(nullptr), right(nullptr), parent(nullptr) {}
        
        Type getValue() const { return value; }
        Color getColor() const { return color; }
        RedBlackNode* getLeft() const { return left; }
        RedBlackNode* getRight() const { return right; }
        RedBlackNode* getParent() const { return parent; }

        void setValue(Type value) { this->value = value; }
        void setColor(Color color) { this->color = color; }
        void setLeft(RedBlackNode* left) { this->left = left; }
        void setRight(RedBlackNode* right) { this->right = right; }
        void setParent(RedBlackNode* parent) { this->parent = parent; }

        void printNode() const 
        {
            std::cout << "Value: " << value << ", Color: " << (color == RED ? "RED" : "BLACK") << std::endl;
        }
};