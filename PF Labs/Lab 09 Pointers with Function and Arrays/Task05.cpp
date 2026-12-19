#include<iostream>
using namespace std;

void splitTime(int total, int* h, int* m, int* s);
void sortTwo(int* a, int* b);
void printTime(const int* h, const int* m, const int* s);

int main()
{
    int tsec = 0, h = 0, m = 0, s = 0;
    cout << "Enter seconds: ";
    cin >> tsec;

    splitTime(tsec, &h, &m, &s);
    printTime(&h, &m, &s);

    int x = 9, y = 4;
    sortTwo(&x, &y);
}

void splitTime(int total, int* h, int* m, int* s)
{
    *h = total/3600;
    *m = (total%3600)/(60);
    *s = total%60;
}

void sortTwo(int* a, int* b)
{
    cout << endl;

    if (*a > *b)
    {
        cout << *b << " " << *a;
    }
    else
    {
        cout << *a << " " << *b;
    }
}

void printTime(const int* h, const int* m, const int* s)
{
    cout << *h << " h " << *m << " m " << *s << " s"; 
}