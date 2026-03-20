#include <iostream>
#include <string>
using namespace std;


struct Element {
    virtual void afficher() const = 0;      // méthode virtuelle pure
    virtual ~Element() {}                   // destructeur virtuel
};


struct Entier : public Element {
    int valeur;
    Entier(int v) : valeur(v) {}
    void afficher() const override {
        cout << valeur;
    }
};

struct Texte : public Element {
    string valeur;
    Texte(string v) : valeur(v) {}
    void afficher() const override {
        cout << valeur;
    }
};

struct Caractere : public Element {
    char valeur;
    Caractere(char v) : valeur(v) {}
    void afficher() const override {
        cout << valeur;
    }
};

struct Double : public Element {
    double valeur;
    Double(double v) : valeur(v) {}
    void afficher() const override {
        cout << valeur;
    }
};

struct Noeud {
    Element* valeur;
    Noeud* suivant;
};

class Liste {
    Noeud* tete = nullptr;
public:
    void ajouterDebut(Element* e) {
        tete = new Noeud{e, tete};
    }

    void afficher() const {
        Noeud* courant = tete;
        while (courant) {
            courant->valeur->afficher();
            cout << " -> ";
            courant = courant->suivant;
        }
        cout << "NULL\n";
    }
};

int main() {
    Liste l;
    l.ajouterDebut(new Entier(42));
    l.ajouterDebut(new Texte("Bonjour"));
    l.ajouterDebut(new Entier(7));
    l.ajouterDebut(new Caractere('A'));
    l.ajouterDebut(new Double(3.14));

    l.afficher();  
}