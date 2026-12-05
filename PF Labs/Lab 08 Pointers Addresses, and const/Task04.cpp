#include <iostream>
using namespace std;

int main() {
    int a = 0, b = 0, c = 0;
    cout << "Enter three values: ";
    cin >> a >> b >> c;

    int *big = &a;
    int *small = &a;

    // Move big and small pointers to the largest and smallest variables
    if (b > *big)   big = &b;
    if (c > *big)   big = &c;

    if (b < *small) small = &b;
    if (c < *small) small = &c;

    cout << "Largest value is " << *big << " in variable ";
    if (big == &a)      cout << "a" << endl;
    else if (big == &b) cout << "b" << endl;
    else                cout << "c" << endl;

    cout << "Smallest value is " << *small << " in variable ";
    if (small == &a)      cout << "a" << endl;
    else if (small == &b) cout << "b" << endl;
    else                  cout << "c" << endl;

    int t = *big;
    *big = *small;
    *small = t;

    cout << "After swap\na = " << a << "\nb = " << b << "\nc = " << c << endl;

    return 0;
}
