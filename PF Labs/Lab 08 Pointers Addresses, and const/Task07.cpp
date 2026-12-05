#include <iostream>
using namespace std;

int main()
{
    int a = 5, b = 8;
    const int* p = &a;
    int* const q = &a;
    //*p = 10;              // line 1: pointer's value is constant, so not allowed 
    //p = &b;               // line 2: allowed
    *q = 20;              // line 3: 
    //q = &b;               // line 4: const 
    a = 30;               // line 5
    const int c = 50;
    //int* r = &c;          // line 6 no c 
    cout << a << " " << b << " " << *p << " " << *q << endl;
    return 0;
}

