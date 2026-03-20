/* 
    Priority queue is an adaptator container that can acess quickly to the element that have a higher priority 
    (by default the higher number) 
    We can use std::stack by passing throught the std::priority_queue as a type of data
*/

#include <iostream>
#include <stack>
#include <queue>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

class Stack
{
    private:
        stack<int> s;
        priority_queue<int> priority;
    public:
        void Stack_Push(int value)
        {
            s.push(value);
        }

        void Stack_Pop()
        {
            if(!s.empty())
            {
                s.pop();
            }
            else
            {
                cout << "Stack is empty, cannot pop." << endl;
            }
        }

    //I have only the access to the top element of the stack
    //I will need a nex temporary stack to display all the elements
    //I will pop the element from the stack and push them into the temporary stack
    //Then return the element to the initiale stack

        void Stack_Display()
        {
            if (s.empty())
            {
                cout << "Stack is empty." << endl;
                return;
            }

            stack<int> tempStack = s; 
            cout << "Stack elements (top to bottom): ";
            while (!tempStack.empty())
            {
                cout << tempStack.top() << " ";
                tempStack.pop();
            }
            cout << endl;
        }

        void Stack_Lenght()
        {
            cout << "Stack length: " << s.size() << endl;
        }

        void Stack_ToPriority_Queue()
        {
            while(!s.empty())
            {
                priority.push(s.top());
                s.pop();
            }
        }

        void Priority_Display()
        {
            priority_queue<int> tempPriority = priority;
            cout << "Priority queue elements (highest to lowest): ";
            while (!tempPriority.empty())
            {
                cout << tempPriority.top() << " ";
                tempPriority.pop();
            }
            cout << endl;
        }

        int Get_Highest_Priority()
        {
            if(!priority.empty())
            {
                return priority.top();
            }
            else
            {
                cout << "Priority queue is empty." << endl;
                return -1;
            }
        }
};


int main()
{
    Stack stack;

    srand(time(0));

    for (int i = 0; i < 20; ++i) {
        int randomNumber = rand() % 1000;
        stack.Stack_Push(randomNumber);
    }

    stack.Stack_Display();
    stack.Stack_Lenght();

    cout << "Transferring the stack to the priority queue"<<endl;
    priority_queue<int> priority_queue;
    stack.Stack_ToPriority_Queue();
    stack.Priority_Display();
    cout << "Highest priority element: " << stack.Get_Highest_Priority() << endl;
    


    return 0;
}



