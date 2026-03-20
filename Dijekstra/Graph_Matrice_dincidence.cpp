#include <iostream>
using namespace std;

class Graph {
private:
    static const int V = 6;
    int adj[V][V];

public:
    Graph() {
        // Initialize with 0
        for (int i = 0; i < V; i++)
            for (int j = 0; j < V; j++)
                adj[i][j] = 0;
    }

    int index(char v) {
        return v - 'A';
    }

    void addEdge(char src, char dest) {
        adj[index(src)][index(dest)] = 1;
    }

    void display() {
        cout << "Adjacency Matrix (Unweighted):\n\n    A B C D E F\n";
        for (int i = 0; i < V; i++) {
            cout << char('A' + i) << " | ";
            for (int j = 0; j < V; j++) {
                cout << adj[i][j] << " ";
            }
            cout << endl;
        }
    }
};

int main() {
    Graph g;

    g.addEdge('A','B');
    g.addEdge('A','D');

    g.addEdge('B','E');

    g.addEdge('D','B');
    g.addEdge('E','D');

    g.addEdge('C','E');
    g.addEdge('C','F');

    g.addEdge('F','F');

    g.display();
    return 0;
}




















/*#include <iostream>
using namespace std;

class Graph {
private:
    static const int V = 5;   // Number of vertices
    int adj[V][V];            // Adjacency matrix

public:
    Graph() {
        // Initialize matrix with 0 (no edge)
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                adj[i][j] = 0;
            }
        }
    }

    int index(char v) {
        return v - 'A';
    }

    void addEdge(char src, char dest, int weight) {
        int i = index(src);
        int j = index(dest);
        adj[i][j] = weight;
    }

    void display() {
        cout << "Adjacency Matrix:\n\n    A  B  C  D  E\n";
        for (int i = 0; i < V; i++) {
            cout << char('A' + i) << " | ";
            for (int j = 0; j < V; j++) {
                cout << adj[i][j] << "  ";
            }
            cout << endl;
        }
    }
};

int main() {
    Graph g;

    // Add edges
    g.addEdge('A', 'B', 10);
    g.addEdge('A', 'C', 5);

    g.addEdge('B', 'C', 2);
    g.addEdge('B', 'D', 1);

    g.addEdge('C', 'B', 3);
    g.addEdge('C', 'D', 9);
    g.addEdge('C', 'E', 2);

    g.addEdge('D', 'E', 4);

    g.addEdge('E', 'D', 6);
    g.addEdge('E', 'A', 7);

    g.display();
    return 0;
}*/
