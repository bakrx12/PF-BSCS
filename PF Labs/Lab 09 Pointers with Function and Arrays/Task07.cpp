#include<iostream>
using namespace std;

int main()
{
    int marks[5] = {45, 60, 38, 72, 55};
    int* p = marks;

    cout << "marks\t\t " << marks << endl;
    cout << "&marks[0]\t " << &marks[0] << endl;
    cout << "p\t\t " << p << endl;

    for (int i = 0; i < 5; i++)
    {
        cout << p[i] << " ";
    }

    p[2] = 100;
    cout << "\nAfter p[2] = 100: marks[2] = " << marks[2];

    //p[2] is changing marks array's values because p is pointing to the array

}