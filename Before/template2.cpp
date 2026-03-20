#include <iostream>
using namespace std;

template <typename T>
class Boite{
    private:
        T contenu;
    public:
        Boite(T c): contenu(c) {}
        T getContenu() { return contenu; }
};


int main()
{
    Boite<int> b1(123);
    Boite<string> b2("Hello, World!");
    cout << "Contenu de b1: " << b1.getContenu() << endl;
    cout << "Contenu de b2: " << b2.getContenu() << endl;
    return 0;
}