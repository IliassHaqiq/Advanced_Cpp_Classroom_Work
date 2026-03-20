#include <iostream>
#define MAX 30
using namespace std;

template <typename T>
class Stack
{
private:
    struct
    {
        T Tab[MAX];
        int NbElem;
    } Table;

public:
    Stack()
    {
        for (int i = 0; i < MAX; i++)
        {
            Table.Tab[i] = T();
        }
        Table.NbElem = 0;
    }

    bool Is_FULL()
    {
        return Table.NbElem == MAX;
    }

    bool Is_Empty()
    {
        return Table.NbElem == 0;
    }

    bool Push(T value)
    {
        if (Is_FULL())
            return false; 
        Table.Tab[Table.NbElem] = value;
        Table.NbElem++;
        return true; 
    }

    bool Pop()    
    {
        if (Is_Empty())
            return false;       //Table already empty
        Table.NbElem--;
        return true;
    }

    void Display()
    {
        if (Is_Empty())
        {
            cout << "Stack already empty" << endl;
            return;
        }
        for (int i = Table.NbElem - 1; i >= 0; i--)
        {
            cout << Table.Tab[i] << " ";
        }
    }
};

int main()
{
    Stack<int> stack;
    stack.Push(10);
    stack.Push(2);
    stack.Push(0);
    stack.Push(1);
    stack.Push(100);
    stack.Display();

    cout <<endl;

    stack.Pop();
    stack.Pop();
    stack.Pop();
    stack.Display();
    cout<< endl;
    Stack<string> stringStack;

    stringStack.Push("Hello");
    stringStack.Push("ILISI 2");
    stringStack.Push("Test1");
    stringStack.Push("Test2");
    stringStack.Display();      //HEllo Ilisi 2 Test1 Test2
    cout<< endl;
    stringStack.Pop();
    stringStack.Display();      //Hello Ilisi 2 Test1
    cout<< endl;      
    stringStack.Pop();
    stringStack.Display();      //Hello Ilsi 2
    cout<< endl;



    return 0;
}
