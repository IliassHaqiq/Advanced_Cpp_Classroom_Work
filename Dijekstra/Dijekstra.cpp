#include <iostream>

using namespace std;

struct Node
{
    char dest;
    int weight;
    Node *next;
};


class Graph
{
    public:
        Node *adj[5];

        Graph()
        {
            for (int i = 0; i < 5; i++)
                adj[i] = NULL;
        }

        int index(char v)
        {
            return v - 'A';
        }

        void addEdge(char src, char dest, int weight) {
            Node* newNode = new Node{dest, weight, adj[index(src)]};
            adj[index(src)] = newNode;
        }

        void display() {
            for (int i = 0; i < 5; i++) {
                cout << char('A' + i) << " -> ";
                Node* temp = adj[i];
                while (temp) {
                    cout << "(" << temp->dest << ", " << temp->weight << ") -> ";
                    temp = temp->next;
                }
                cout << "NULL\n";
            }
        }
};



int main() {
    Graph g;

    g.addEdge('A', 'B', 10);
    g.addEdge('A', 'C', 5);

    g.addEdge('B', 'C', 2);
    g.addEdge('B', 'D', 1);

    g.addEdge('C', 'B', 3);
    g.addEdge('C', 'E', 2);
    g.addEdge('C', 'D', 9);

    g.addEdge('D', 'E', 4);

    g.addEdge('E', 'D', 6);
    g.addEdge('E', 'A', 7);

    g.display();
    return 0;
}
