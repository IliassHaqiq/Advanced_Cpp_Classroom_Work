#ifndef REDBLACKNODE_HPP_INCLUDED
#define REDBLACKNODE_HPP_INCLUDED

#include <iostream>

// Couleurs possibles pour les nœuds rouge-noir
enum CouleurRN { Rouge, Noire };

// Nœud d'arbre rouge-noir générique
template <typename Type>
class RougeNoirNode
{
private:
    Type valeur;
    CouleurRN couleur;
    RougeNoirNode* gauche;
    RougeNoirNode* droite;
    RougeNoirNode* parent;

public:
    explicit RougeNoirNode(const Type& v,
                           CouleurRN c = Rouge,
                           RougeNoirNode* g = nullptr,
                           RougeNoirNode* d = nullptr,
                           RougeNoirNode* p = nullptr)
        : valeur(v), couleur(c), gauche(g), droite(d), parent(p)
    {}

    // Getters / setters utilisés par RougeNoirArbre dans RedBlackTree.h
    Type getValeur() const { return valeur; }
    void setValeur(const Type& v) { valeur = v; }

    CouleurRN getCouleur() const { return couleur; }
    void setCouleur(CouleurRN c) { couleur = c; }

    RougeNoirNode* getGauche() const { return gauche; }
    RougeNoirNode* getDroite() const { return droite; }
    RougeNoirNode* getParent() const { return parent; }

    void setGauche(RougeNoirNode* n) { gauche = n; }
    void setDroite(RougeNoirNode* n) { droite = n; }
    void setParent(RougeNoirNode* n) { parent = n; }

    // Affichage simple pour le parcours InOrder
    void print() const
    {
        std::cout << valeur << " ";
    }
};

#endif // REDBLACKNODE_HPP_INCLUDED