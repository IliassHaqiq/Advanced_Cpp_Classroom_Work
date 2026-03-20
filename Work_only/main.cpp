#include <iostream>
#include <stack>
#include <vector>
#include <random>
#include <chrono>

class Stack
{
private:
    std::stack<int> s;

public:
    void push(int value)
    {
        s.push(value);
    }

    void pop()
    {
        if (!s.empty())
        {
            s.pop();
        }
        else
        {
            std::cout << "Stack is empty, cannot pop." << std::endl;
        }
    }

    int top() const
    {
        if (!s.empty())
        {
            return s.top();
        }
        throw std::runtime_error("Stack is empty, cannot get top element.");
    }

    bool empty() const
    {
        return s.empty();
    }
    size_t size() const
    {
        return s.size();
    }

    void display() const
    {
        if (s.empty())
        {
            std::cout << "Stack is empty." << std::endl;
            return;
        }

        std::stack<int> tempStack = s; 
        std::cout << "Stack elements (top to bottom): ";
        while (!tempStack.empty())
        {
            std::cout << tempStack.top() << " ";
            tempStack.pop();
        }
        std::cout << std::endl;
    }

    void clear()
    {
        while (!s.empty())
        {
            s.pop();
        }
    }
};

int main()
{
    Stack stack;

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(0, 999);

    std::cout << "Pushing 20 random numbers onto the stack..." << std::endl;
    for (int i = 0; i < 20; ++i)
    {
        int randomNumber = distrib(gen);
        stack.push(randomNumber);
    }

    //Affichage de la pile
    stack.display();
    std::cout << "Stack size: " << stack.size() << std::endl;

    // Demonstrate pop operation
    std::cout << "\nPopping top element: " << stack.top() << std::endl;
    stack.pop();
    
    stack.display();
    std::cout << "Stack size after pop: " << stack.size() << std::endl;

    return 0;
}