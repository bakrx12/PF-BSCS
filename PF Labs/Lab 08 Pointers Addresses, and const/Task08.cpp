#include<iostream>
using namespace std;
int main() {
    int n = 12, m = 0;
    double d = 2.5;
    int* p = &n;            // p should point to n
    int* q = &m;                // q should point to m
    *q = 4;                // store 4 in m through q
    double* r = &d;        // r should point to d
    int *s, *t;             // s and t should both be pointers
    s = &n;
    t = &m;
    int* z = nullptr;      // z points nowhere on purpose
    cout << *p << " " << m << " " << *r << " " << *s + *t << endl;
    if (z != nullptr) {
        cout << *z << endl;    // print *z only if z points somewhere,
    }
    else
    {
        cout << "z points nowhere";  // otherwise print: z points nowhere.
    } 
                          
    return 0;
}
