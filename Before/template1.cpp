#include <iostream>
using namespace std;

template <typename T>
T add(T a, T b)
{
    return a + b;
}


int main()
{
    cout << "Sum of integers: " << add(5,10) << endl;
    cout << "Sum of doubles: " << add(5.5,10.3) << endl;
    cout << "Sum of floats: " << add(5.5f,10.3f) << endl;
    cout << "Sum of strings: " << add(string("Hello, "), string("World!")) << endl;
    cout << "Sum of chars: " << add('A', 'B') << endl;
    /*cout << "test of integers and double" << add(5,10.3) << endl; // This will cause a compilation error
    cout << "test of floats and double" << add(5.5f,10.3) << endl; // This will cause a compilation error*/
    return 0;
}