#include<iostream>

using namespace std;

template <typename T>
class Stack
{
    private:
        struct TableauStruct
        {
            T* Tab;           
            int capacity;     
            int NbElem;       
        } Tableau;

    public:
        Stack()
        {
            Tableau.capacity = 4; 
            Tableau.NbElem = 0;  
            Tableau.Tab = new T[Tableau.capacity]; 
        }

        ~Stack()
        {
            delete[] Tableau.Tab; 
        }

        bool Is_Full()
        {
            return Tableau.NbElem == Tableau.capacity;
        }

        bool Is_Empty()
        {
            return Tableau.NbElem == 0;
        }

        int Push(T value)
        {
            if (Is_Full())
            {
                int newCapacity = static_cast<int>(Tableau.capacity * 1.5);
                T* newTab = new T[newCapacity];
                for (int i = 0; i < Tableau.NbElem; i++)
                {
                    newTab[i] = Tableau.Tab[i];
                }
                delete[] Tableau.Tab;
                Tableau.Tab = newTab;
                Tableau.capacity = newCapacity;
            }
            Tableau.Tab[Tableau.NbElem++] = value;
            return 1; // Successful push
        }

        int Pop()
        {
            if (Is_Empty()) return 0; 
            Tableau.NbElem--;
            if (Tableau.NbElem < Tableau.capacity / 4 && Tableau.capacity > 4)
            {
                
                Tableau.capacity /= 2;
                T* newTab = new T[Tableau.capacity];
                for (int i = 0; i < Tableau.NbElem; i++)
                {
                    newTab[i] = Tableau.Tab[i];
                }
                delete[] Tableau.Tab;
                Tableau.Tab = newTab;
            }
            return 1; // Successful pop
        }

        void Display()
        {
            if (Is_Empty())
            {
                cout << "Stack already empty" << endl;
                return;
            }
            for (int i = Tableau.NbElem - 1; i >= 0; i--)
            {
                cout << Tableau.Tab[i] << " ";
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
    stack.Display(); // Output: 30 20 10
    stack.Pop();
    stack.Display(); // Output: 20 10
    return 0;
}
