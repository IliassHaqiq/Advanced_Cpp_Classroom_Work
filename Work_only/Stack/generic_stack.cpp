#include<iostream>
using namespace std;

template <typename T>

class Stack{
    private:
        struct Noeud{
            T value;
            Noeud *next;
        };
        Noeud *top;
    public:
        Stack()
        {
            top = nullptr;
        }

        void Push (T value)
        {
            Noeud *newNode = new Noeud();      
            newNode->value = value;
            newNode->next = top;
            top = newNode;
        }

        void Pop ()
        {
            if(top == nullptr)
            {
                cout << "Stack already empty" << endl;
                return;
            }
            Noeud *temp = top;
            top = top->next;
            delete temp;
        }

        void Display()
        {
            Noeud *current = top;
            while(current != nullptr)
            {
                cout << current->value << " ";
                current = current->next;
            }
            cout << endl;
        }
};

int main()
{
    Stack<int> stack;
    stack.Push(10);
    stack.Push(20);
    stack.Push(30);
    stack.Display(); 
    stack.Pop();
    stack.Display(); 
    Stack<string> stringStack;
    stringStack.Push("Hello");
    stringStack.Push("World");
    stringStack.Display();  
    stringStack.Pop();
    stringStack.Display(); 
    return 0;
}

