#include<iostream>
using namespace std;

//if header was just p, then it would make a simple variable instead of making a pointer
//thatswhy we need to specify pointer with * symbol (int *p) so function knows what to work with
void clockitt(int *p);

int main()
{
    int x;
    cout << "Enter value of x: ";
    cin >> x;

    clockitt(&x);
    cout << "After first call: " << x;
    clockitt(&x);
    cout << "\nAfter second call: " << x;
    cout << x;
}

void clockitt(int *p)
{
    *p = *p * 2;
}