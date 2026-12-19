#include<iostream>
using namespace std;

int main()
{
    int n;
    int *p = &n;

    cout << "Enter n: ";
    cin >> n;

    cout << "n = " << n << "\n*p = " << *p << "\n&n = " << &n << "\np = " << p;
    *p = *p * 3;
    cout << "\nAFTER *p *3: " << n; 
}