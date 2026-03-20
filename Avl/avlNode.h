#include <iostream>
#include <vector>

static bool Direction = false;

template <typename Type>
class Node
{
private:
    Type Valeur;
    unsigned int Hauteur;
    std::vector<Node*> Fils; // index 0 = gauche, index 1 = droite

public:
    Node(const Type& valeur) : Valeur(valeur), Hauteur(0), Fils(2, nullptr) {}

    int CalculBalanceFactorNode()
    {
        int hauteurGauche = (this->Fils[0] != nullptr) ? this->Fils[0]->Hauteur + 1 : 0;
        int hauteurDroite = (this->Fils[1] != nullptr) ? this->Fils[1]->Hauteur + 1 : 0;
        return hauteurGauche - hauteurDroite;
    }

    Type getValeur() const
    {
        return this->Valeur;
    }

    void setValeur(const Type& valeur)
    {
        this->Valeur = valeur;
    }

    Node* getFilsGauche() const
    {
        return this->Fils[0];
    }

    Node* getFilsDroite() const
    {
        return this->Fils[1];
    }

    void setFilsGauche(Node* gauche)
    {
        this->Fils[0] = gauche;
    }

    void setFilsDroite(Node* droite)
    {
        this->Fils[1] = droite;
    }

    bool hasFilsGauche() const
    {
        return this->Fils[0] != nullptr;
    }

    bool hasFilsDroite() const
    {
        return this->Fils[1] != nullptr;
    }

    Node* insertNode(const Type& valeur)
    {
        if (valeur < this->Valeur)
        {
            if (!this->Fils[0])
                this->Fils[0] = new Node(valeur);
            else
                this->Fils[0] = this->Fils[0]->insertNode(valeur);
        }
        else if (valeur > this->Valeur)
        {
            if (!this->Fils[1])
                this->Fils[1] = new Node(valeur);
            else
                this->Fils[1] = this->Fils[1]->insertNode(valeur);
        }

        this->CalculHauteurNode();
        return this->balanceNode();
    }

    ~Node()
    {
        delete this->Fils[0];
        delete this->Fils[1];
    }

    Node* removeNode(const Type& valeur)
    {
        if (valeur < this->Valeur)
        {
            if (this->Fils[0])
                this->Fils[0] = this->Fils[0]->removeNode(valeur);
        }
        else if (valeur > this->Valeur)
        {
            if (this->Fils[1])
                this->Fils[1] = this->Fils[1]->removeNode(valeur);
        }
        else
        {
            // Node to delete found
            if (!this->Fils[0] && !this->Fils[1])
            {
                // Leaf node
                delete this;
                return nullptr;
            }
            else if (!this->Fils[0])
            {
                // Only right child
                Node* temp = this->Fils[1];
                this->Fils[1] = nullptr;
                delete this;
                return temp;
            }
            else if (!this->Fils[1])
            {
                // Only left child
                Node* temp = this->Fils[0];
                this->Fils[0] = nullptr;
                delete this;
                return temp;
            }
            else
            {
                // Two children: get max from left subtree
                Node* maxLeft = this->Fils[0]->getMax();
                this->Valeur = maxLeft->Valeur;
                this->Fils[0] = this->Fils[0]->removeNode(maxLeft->Valeur);
            }
        }

        if (this != nullptr)
        {
            this->CalculHauteurNode();
            return this->balanceNode();
        }
        return this;
    }

    Node& rightRotation()
    {
        Node* newRoot = this->Fils[0];
        this->Fils[0] = newRoot->Fils[1];
        newRoot->Fils[1] = this;

        this->CalculHauteurNode();
        newRoot->CalculHauteurNode();

        return *newRoot;
    }

    Node& leftRotation()
    {
        Node* newRoot = this->Fils[1];
        this->Fils[1] = newRoot->Fils[0];
        newRoot->Fils[0] = this;

        this->CalculHauteurNode();
        newRoot->CalculHauteurNode();

        return *newRoot;
    }

    Node& rightLeftRotation()
    {
        this->Fils[1] = &(this->Fils[1]->rightRotation());
        return this->leftRotation();
    }

    Node& leftRightRotation()
    {
        this->Fils[0] = &(this->Fils[0]->leftRotation());
        return this->rightRotation();
    }

    Node* balanceNode()
    {
        int balance = this->CalculBalanceFactorNode();

        // Left heavy
        if (balance > 1)
        {
            if (this->Fils[0]->CalculBalanceFactorNode() >= 0)
                return &this->rightRotation();
            else
                return &this->leftRightRotation();
        }
        // Right heavy
        else if (balance < -1)
        {
            if (this->Fils[1]->CalculBalanceFactorNode() <= 0)
                return &this->leftRotation();
            else
                return &this->rightLeftRotation();
        }

        return this;
    }

    int CalculHauteurNode()
    {
        int hauteurGauche = (this->Fils[0] != nullptr) ? this->Fils[0]->Hauteur + 1 : 0;
        int hauteurDroite = (this->Fils[1] != nullptr) ? this->Fils[1]->Hauteur + 1 : 0;
        this->Hauteur = (hauteurGauche > hauteurDroite) ? hauteurGauche : hauteurDroite;
        return this->Hauteur;
    }

    Node* valeurIsAlreadyExist(const Type& valeur) const
    {
        if (valeur == this->Valeur)
            return (Node*)this;
        else if (valeur < this->Valeur && this->Fils[0])
            return this->Fils[0]->valeurIsAlreadyExist(valeur);
        else if (valeur > this->Valeur && this->Fils[1])
            return this->Fils[1]->valeurIsAlreadyExist(valeur);
        return nullptr;
    }

    friend std::ostream& operator<<(std::ostream& out, const Node& node)
    {
        out << node.Valeur;
        return out;
    }

    Node* getMax() const
    {
        return (this->Fils[1] == nullptr) ? (Node*)this : this->Fils[1]->getMax();
    }
};  