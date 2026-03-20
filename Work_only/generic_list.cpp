#include <iostream>
#include <string>

using namespace std;

class Element
{
    public:
         virtual ~Element(){};
        virtual void print() const = 0;
        virtual string GetType() const = 0;
};

class intElement: public Element
{
    private: 
        int value;
    public: 
        intElement(int v): value(v) {}
        void print() const override { cout << value; }
        string GetType() const override { return "int"; }   
        int GetValue() const { return value; }
};


class doubleElement: public Element
{
    private:
        double value;
    public:
        doubleElement(double v): value(v){}
        void print() const override { cout << value; }
        string GetType() const override { return "double"; }
        double GetValue() const { return value; }
};


class stringElement: public Element
{
    private:
        string value;
    public:
        stringElement(string v): value(v){}
        void print() const override { cout << value; }
        string GetType() const override { return "string"; }
        string GetValue() const { return value; }
};


class charElement: public Element
{
    private:
        char value;
    public:
        charElement(char v): value(v){}
        void print() const override { cout << value; }
        string GetType() const override { return "char"; }
        char GetValue() const { return value; }
};


class Node
{
    public:
        Element* data;
        Node* next;
        Node(Element* e): data(e), next(nullptr) {}
};

class List
{
    private:
        Node* head;
        Node* tail;
    public:
        List(): head(nullptr), tail(nullptr) {}
        ~List()
        {
            while (head != nullptr)
            {
                RemoveAt(0);
            }
        }

        void Add(Element* e)
        {
            Node* newNode = new Node(e);
            if (head == nullptr) // If the list is empty
            {
                head = tail = newNode;
            }
            else
            {
                tail->next = newNode;
                tail = newNode;
            }
        }

        void RemoveAt(int index)
        {
            if (head == nullptr)
            {
                cout << "List is empty, cannot remove." << endl;
                return;
            }

            if (index == 0) // Remove the head
            {
                Node* temp = head;
                head = head->next;
                if (head == nullptr) // If the list becomes empty
                {
                    tail = nullptr;
                }
                delete temp->data;
                delete temp;
                return;
            }

            Node* current = head;
            Node* previous = nullptr;
            int currentIndex = 0;

            while (current != nullptr && currentIndex < index)
            {
                previous = current;
                current = current->next;
                currentIndex++;
            }

            if (current == nullptr) // Index out of bounds
            {
                cout << "Index out of bounds, cannot remove." << endl;
                return;
            }

            previous->next = current->next;
            if (current == tail) // If removing the tail
            {
                tail = previous;
            }
            delete current->data;
            delete current;
        }

        void Display() const
        {
            Node* current = head;
            while (current != nullptr)
            {
                current->data->print();
                cout << " ";
                current = current->next;
            }
            cout << endl;
        }
};

int main()
{
    List list;

    list.Add(new intElement(42));
    list.Add(new doubleElement(3.14));
    list.Add(new stringElement("Hello"));
    list.Add(new charElement('A'));

    cout << "List contents: ";
    list.Display();

    list.RemoveAt(2);
    cout << "After removing at index 2, list contents: \n";
    list.Display();

    list.RemoveAt(0);
    cout << "After removing at index 0, list contents: \n";
    list.Display();

    list.RemoveAt(1);
    cout << "After removing at index 1, list contents: \n";
    list.Display();

    list.RemoveAt(0);
    cout << "After removing all elements, list contents: \n";
    list.RemoveAt(0); // Attempt to remove from empty list
    return 0;
}