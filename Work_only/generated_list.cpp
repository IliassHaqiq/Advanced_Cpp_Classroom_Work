#include <iostream>

using namespace std;

template <typename T>

class List
{
    private:
        struct Node
        {
            T value;
            Node *next;
        }
        Node *head;
    public:

        List()
        {
            head = nullptr;
        }

        int Lenght ()
        {
            int count = 0;
            Node *current = head;
            while(current != nullptr)
            {
                count++;
                current = current->next;
            }
            return count;
        }

        int IsEmpty()
        {
            return head == nullptr;
        }

        void InsertAtBeginning (T value)
        {
            Node *newNode = new Node();
            newNode->value = value;
            newNode->next = head;
            head = newNode;
        }

        void InsertAtEnd (T value)
        {
            Node *newNode = new Node();
            newNode = value;
            newNode->next = nullptr;
            if(head == nullptr)
            {
                head = newNode;
                return;
            }
            Node *current = head;
            while(current->next != nullptr)
            {
                current = current->next;
            }
            current->next = newNode;
        }

        void Display()
        {
            Node *current = head;
            while(current != nullptr)
            {
                cout << current->value << " ";
                current = current->next;
            }
            cout << endl;
        }
};