#include<iostream>
using namespace std;

void divide(int a, int b, int* q, int* r);   

int main()
{
    int x, y, qf, rf;
    int *q = &qf;
    int *r = &rf;
    cout << "Enter two numbers: ";
    cin >> x >> y;
    while (y == 0)
    {
        cout << "\nNumber cannot be divided by zero.";
        cout << "\nEnter y again: ";
        cin >> y;
    }

    divide(x,y,&qf,&rf);

    cout << x << "/" << y << " = " << *q << " remainder " << *r;
}

void divide(int a, int b, int* q, int* r)
{
    *q = a / b;
    *r = a % b;
}
