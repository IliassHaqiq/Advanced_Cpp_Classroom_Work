#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>

using namespace std;

class FileString
{
    private:
        vector<string> elements;
    public:
        bool loadFromFile(const string &path)
        {
            elements.clear();
            ifstream input(path);       //Open the file
            if (!input.is_open())
            {
                return false;
            }
            string token;
            while (input >> token)
            {
                elements.push_back(token);
            }

            return true;
        }

        void sortAscending()
        {
            sort(elements.begin(), elements.end());
        }

        void sortDescending()
        {
            sort(elements.begin(), elements.end(), greater<string>());
        }

        void print(ostream &out) const
        {
            for (auto it = elements.cbegin(); it != elements.cend(); ++it)
            {
                out << *it << '\n';
            }
        }

        void SearchingStl(const string &value) const
        {
            for(const auto &elem : elements)
            {
                if(elem.find(value)!= string::npos)
                {
                    cout<<"value found: "<<elem<<endl;
                    return;
                }
                cout<<"value not found" <<endl;
            }
        }

        bool Searching(const string &value) const
        {
            for(const auto &elem : elements)
            {
                if (elem == value)
                {
                    cout<<"value found: "<<elem<<endl;
                    return true;
                }
            }
            cout <<"value not found"<<endl;
            return false;
        }
};

int main()
{
    FileString fs;
    if (!fs.loadFromFile("input.txt"))
    {
        cout << "Impossible d'ouvrir le fichier input.txt" << endl;
        return 1;
    }

    fs.sortAscending();
    fs.print(cout);
    cout <<"Impression descendante"<<endl;
    fs.sortDescending();
    fs.print(cout);

    fs.Searching("example");
    fs.Searching("DDDD");

    fs.SearchingStl("ili");

    return 0;
}