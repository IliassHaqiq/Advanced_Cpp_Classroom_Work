#include <queue>
#include "Node.h"

template <typename T>

class Tree
{
    private:
        Node<T>* root;
    public:
        Arbre() : root(nullptr) {}
        ~Arbre()
        {
            delete root;
            root = nullptr;
        }

        //Parcours en largeur
        void BFS() const
        {
            if(!root)
                return;
            std::queue<Node<T>*> q;
            q.push(root);
            while (!q.empty())
            {
                Node<T>* current = q.front();
                q.pop();
                //std::cout << current->getKey() << " ";
                if(current->getLeft())
                    q.push(current->getLeft());
                if(current->getRight())
                    q.push(current->getRight());
            }
        }

        int Insert(int key , const T& value)
        {
            Node<T>* newNode = new Node<T>(key, value);

            if(!root)
            {
                root = newNode;
                return 1; // Insertion réussie
            }

            Node<T>* current = root;
            Node<T>* parent = nullptr;
            while(current)
            {
                parent = current;
                if(key < current->getKey())
                {
                    current = current->getLeft();
                }
                else if(key > current->getKey())
                {
                    current = current->getRight();
                }
                else
                {
                    // La clé existe déjà, mise à jour de la valeur
                    current->setData(value);
                    delete newNode; // Libérer la mémoire du nouveau nœud non utilisé
                    return 0; // Mise à jour réussie
                }
            }
            if(key < parent->getKey())
            {
                parent->setLeft(newNode);
            }
            else
            {
                parent->setRight(newNode);
            }

            return 1; // Insertion réussie
        }

        Node<T>* Search(int key) const
        {
            Node<T>* current = root;
            while(current)
            {
                if(key == current->getKey())
                {
                    return current; // Nœud trouvé
                }
                else if(key < current->getKey())
                {
                    current = current->getLeft();
                }
                else
                {
                    current = current->getRight();
                }
            }
            return nullptr; // Nœud non trouvé
        }

        Node <T>* getRoot() const { return root; }

        Node<T>* MaxNode() const
        {
            if(!root)
                return nullptr;
            Node<T>* current = root;
            while(current->getRight())
            {
                current = current->getRight();
            }
            return current;
        }

        int remove(int key)
        {
            Node<T>* current = root;
            Node<T>* parent = nullptr;
            while(current && current->getKey() != key)
            {
                parent = current;
                if(key < current->getKey())
                {
                    current = current->getLeft();
                }
                else
                {
                    current = current->getRight();
                }
            }
            if(!current)
            {
                return 0; // Nœud non trouvé
            }

            // Cas 1: Le nœud à supprimer n'a pas d'enfants
            if(!current->getLeft() && !current->getRight())
            {
                if(current == root)
                {
                    root = nullptr;
                }
                else if(parent->getLeft() == current)
                {
                    parent->setLeft(nullptr);
                }
                else
                {
                    parent->setRight(nullptr);
                }
                delete current;
            }
            // Cas 2: Le nœud à supprimer a un seul enfant
            else if(!current->getLeft() || !current->getRight())
            {
                Node<T>* child = current->getLeft() ? current->getLeft() : current->getRight();
                if(current == root)
                {
                    root = child;
                }
                else if(parent->getLeft() == current)
                {
                    parent->setLeft(child);
                }
                else
                {
                    parent->setRight(child);
                }
                delete current;
            }
            // Cas 3: Le nœud à supprimer a deux enfants
            else
            {
                Node<T>* successorParent = current;
                Node<T>* successor = current->getRight();
                while(successor->getLeft())
                {
                    successorParent = successor;
                    successor = successor->getLeft();
                }
                current->setData(successor->getData());
                current->setKey(successor->getKey());
                if(successorParent->getLeft() == successor)
                {
                    successorParent->setLeft(successor->getRight());
                }
                else
                {
                    successorParent->setRight(successor->getRight());
                }
                delete successor;
            }
            return 1; // Suppression réussie
        }

};