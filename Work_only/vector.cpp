#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>

using namespace std;

class FichierTexte
{
private:
    vector<string> elements;

public:
    // Charger le contenu du fichier dans le vecteur
    bool chargerDepuisFichier(const string &chemin)
    {
        elements.clear();
        ifstream fichier(chemin);
        if (!fichier.is_open())
        {
            return false;
        }

        string mot;
        while (fichier >> mot)
        {
            elements.push_back(mot);
        }

        return true;
    }

    // Trier les éléments par ordre croissant (alphabétique)
    void trierCroissant()
    {
        sort(elements.begin(), elements.end());
    }

    // Trier les éléments par ordre décroissant
    void trierDecroissant()
    {
        sort(elements.begin(), elements.end(), greater<string>());
    }

    // Afficher les éléments du fichier
    void afficher(ostream &out) const
    {
        for (const auto &elem : elements)
        {
            out << elem << '\n';
        }
    }

    // Recherche exacte d'une valeur
    bool rechercher(const string &valeur) const
    {
        for (const auto &elem : elements)
        {
            if (elem == valeur)
            {
                cout << "Valeur trouvee : " << elem << endl;
                return true;
            }
        }
        cout << "Valeur non trouvee." << endl;
        return false;
    }

   bool rechercherDichotomique(const string &valeur) const
{
    int gauche = 0;
    int droit = elements.size() - 1;

    while (gauche <= droit)
    {
        int milieu = (droit + gauche) / 2;
        if (elements[milieu] == valeur)
        {
            cout << "Valeur trouvee : " << valeur << endl;
            return true;
        }
        else if (elements[milieu] < valeur)
        {
            gauche = milieu + 1;
        }
        else
        {
            droit = milieu - 1;
        }
    }

    cout << "Valeur non trouvee." << endl;
    return false;  // ✅ manquait
}

    // Recherche partielle (sous-chaîne)
    void rechercherPartiel(const string &valeur) const
    {
        bool trouve = false;
        for (const auto &elem : elements)
        {
            if (elem.find(valeur) != string::npos)
            {
                cout << "Sous-chaine trouvee dans : " << elem << endl;
                trouve = true;
            }
        }
        if (!trouve)
        {
            cout << "Aucune correspondance trouvee pour \"" << valeur << "\"." << endl;
        }
    }
};

int main()
{
    FichierTexte fichier;

    if (!fichier.chargerDepuisFichier("input.txt"))
    {
        cout << "Impossible d'ouvrir le fichier 'input.txt'." << endl;
        return 1;
    }

    cout << "=== Contenu trie par ordre croissant ===" << endl;
    fichier.trierCroissant();
    fichier.afficher(cout);

    cout << "\n=== Contenu trie par ordre decroissant ===" << endl;
    fichier.trierDecroissant();
    fichier.afficher(cout);

    cout << "\n=== Recherche exacte ===" << endl;
    fichier.rechercherDichotomique("ami");

    cout << "\n=== Recherche partielle ===" << endl;
    fichier.rechercherPartiel("ili");

    return 0;
}