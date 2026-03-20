#include <iostream>

using namespace std;
template <typename T>

class Node
{
    private:
        int key;
        T data;
        Node *right;
        Node *left;

    public:
        Node(int key , T data) : key(key),data(data),right(nullptr),left(nullptr){}
        ~Node()
        {
            delete left;
            delete right;
        }

        int getKey() const { return key; }
        T getData() const { return data; }
        Node* getRight() const { return right; }
        Node* getLeft() const { return left; }
        void setData(T data) { this->data = data; }
        void setRight(Node* right) { this->right = right; }
        void setLeft(Node* left) { this->left = left; }
        

        Node *insertNode(int key, T data)
        {
            if(key < this->key)
            {
                if(left == nullptr)
                {
                    left = new Node(key, data);
                    return left;
                }
                left->insertNode(key,data);
                return left;
            }  
            else if(key > this->key)
            {
                if(right == nullptr)
                {
                    right = new Node(key, data);
                    return right;
                }
                right->insertNode(key,data);
                return right;
            }
            else
            {
                this->data = data;
                return this;
            }
        }

        Node *search(int key)
        {
            if(key == this->key)
            {
                return this;
            }
            if(key < this->key && left != nullptr)
            {
                return left->search(key);
            }
            if(key > this->key && right != nullptr)
            {
                return right->search(key);
            }
            return nullptr;
        }

        Node *findMax()
        {
            if(right == nullptr)
            {
                return this;
            }
            return right->findMax();
        }

        Node *deleteNode(int key)
        {
            if(key < this->key && left != nullptr)
            {
                left = left->deleteNode(key);
            }
            else if(key > this->key && right != nullptr)
            {
                right = right->deleteNode(key);
            }
            else
            {
                if(left == nullptr && right == nullptr)
                {
                    delete this;
                    return nullptr;
                }
                else if(left == nullptr)
                {
                    Node *temp = right;
                    delete this;
                    return temp;
                }
                else if(right == nullptr)
                {
                    Node *temp = left;
                    delete this;
                    return temp;
                }
                else
                {
                    Node *maxNode = left->findMax();
                    this->key = maxNode->key;
                    this->data = maxNode->data;
                    left = left->deleteNode(maxNode->key);
                }
            }
            return this;
        }

        friend std::ostream &operator<<(std::ostream &os, const Node &node)
        {
            os << "Key: " << node.key << ", Data: " << node.data;
            return os;
        }
};