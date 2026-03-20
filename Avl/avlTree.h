#include <iostream>
#include "avlNode.h"

template <typename Type>
class Tree
{
private:
    Node<Type>* monRacine;

public:
    Tree() : monRacine(nullptr) {}

    ~Tree()
    {
        delete monRacine;
    }

    Node<Type>* getRootOfTree() const
    {
        return this->monRacine;
    }

    int insertionInBinaireTree(const Type& valeur)
    {
        if (Node<Type>* monValue = this->valeurIsAlreadyExistInTree(valeur))
        {
            monValue->setValeur(valeur);
            return 1;
        }

        if (!this->monRacine)
            this->monRacine = new Node<Type>(valeur);
        else
            this->monRacine = this->monRacine->insertNode(valeur);

        return 1;
    }

    Node<Type>* valeurIsAlreadyExistInTree(const Type& valeur) const
    {
        if (!this->monRacine)
            return nullptr;

        return this->monRacine->valeurIsAlreadyExist(valeur);
    }

    Node<Type>* getMaxFromTree() const
    {
        return this->monRacine ? this->monRacine->getMax() : nullptr;
    }

    int removeFromTree(const Type& valeur)
    {
        if (!this->monRacine || !this->valeurIsAlreadyExistInTree(valeur))
            return 0;

        this->monRacine = this->monRacine->removeNode(valeur);
        return 1;
    }

    Node<Type>* insertInAvlTree(const Type& valeur)
    {
        if (!this->monRacine)
            this->monRacine = new Node<Type>(valeur);
        else
        {
            this->monRacine = this->monRacine->insertNode(valeur);
            this->monRacine = this->monRacine->balanceNode();
        }

        return this->monRacine;
    }

    Node<Type>* removeFromAvlTree(const Type& value)
    {
        if (!this->monRacine || !this->valeurIsAlreadyExistInTree(value))
            return nullptr;

        this->monRacine = this->monRacine->removeNode(value);

        if (this->monRacine)
            this->monRacine = this->monRacine->balanceNode();

        return this->monRacine;
    }
};