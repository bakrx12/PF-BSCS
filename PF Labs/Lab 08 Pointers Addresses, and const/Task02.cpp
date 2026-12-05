#include<iostream>
using namespace std;

int main()
{

    //step 0 (declare x and *p to 0)

    int x = 0;
    int *p = &x;

    //step 1 (x, *p, &x, p and &p)

    cout << "Enter a number: ";
    cin >> *p;

    cout << endl << "Variable \t Value" << endl
                                << "x \t\t\t " << x << endl
                                << "*p \t\t\t " << *p << endl
                                << "&x \t\t\t " << &x << endl
                                << "p \t\t\t " << p << endl 
                                << "&p \t\t\t " << &p << endl; 

    
    
    //step 2 (add 10 through p)

    *p = *p + 10;

        cout << endl << "*p + 10" << endl
                                << "x \t\t\t " << x << endl
                                << "*p \t\t\t " << *p << endl
                                << "&x \t\t\t " << &x << endl
                                << "p \t\t\t " << p << endl 
                                << "&p \t\t\t " << &p << endl; 

    //step 3 (set x to 7)

    x = 7;

    cout << endl << "AFTER *x=7" << endl
                                << "x \t\t\t " << x << endl
                                << "*p \t\t\t " << *p << endl
                                << "&x \t\t\t " << &x << endl
                                << "p \t\t\t " << p << endl 
                                << "&p \t\t\t " << &p << endl; 


    

}