#include <iostream>
#include <vector>
using namespace std;


template <typename T>

class Stack
{
    private: 
        vector<T> elements;
    public:
        Stack()
        {
            elements.clear();
        }

        void Push (T value)
        {
            elements.push_back(value);
        }

        void Pop ()
        {
            if(elements.empty())
            {
                cout << "Stack already empty" << endl;
                return;
            }
            elements.pop_back();
        }

        void Display()
        {
            if(elements.empty())
            {
                cout << "Stack already empty" << endl;
                return;
            }
            for(int i = elements.size() - 1; i >= 0; i--)
            {
                cout << elements[i] << " ";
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
    stack.Push(2025);
    stack.Display();            
    stack.Pop();
    stack.Display();            
    Stack<string> stringStack;
    stringStack.Push("Hello");
    stringStack.Push("ILISI 2");
    stringStack.Push("Test");
    stringStack.Push("Test2");
    stringStack.Display();     
    stringStack.Pop();
    stringStack.Display();     
    return 0;
}