#include<iostream>
using namespace std;

void swappie(int *a, int *b);

int main()
{
    int x, y;
    cout << "Enter x and y: ";
    cin >> x >> y;
    swappie(&x, &y);
    cout << "After swap x: " << x;
    cout << "\nAfter swap y: " << y;
}

void swappie(int *a, int *b)
{
    int t = *a;
    *a = *b;
    *b = t;
}
