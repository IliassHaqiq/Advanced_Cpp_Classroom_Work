#include <iostream>
#include <vector>

using namespace std;

int main()
{
    vector<string> caractere;
    string c;
    cout << "Entrez une phrase :" << endl;
    while(true)
    {
        cin >> c;
        if (c == ".") break;
        caractere.push_back(c);
    }
    cout << "Vous avez entré la phrase suivante :" << endl;
    for (vector<string>::iterator it = caractere.begin(); it != caractere.end(); ++it) 
    {
        cout << *it << "\n"; 
    }
    cout << endl;


    /*while (true)
    {
        cin >> c;
        if (c == '.') break;
        caractere.push_back(c);
    }
    cout << "Vous avez entré les caractères suivants :" << endl;
    for (string c : caractere)
    {
        cout << c << " ";
    }
    cout << endl;*/
    return 0;

}
