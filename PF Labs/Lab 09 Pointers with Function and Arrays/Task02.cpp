#include<iostream>
using namespace std;
 int main()
 {
    int marks = 72;
    int bonus = 5;
    const int *view  = &marks;

    cout << "Marks (via view): " << *view;

    //reason:
    //changing marks is allowed because pointer itself is read-only
    //but the variable itself isnt const so we can change

    marks = marks + 10;
    cout << "\nAfter Marks changes: " << *view;
    
    view = &bonus;

    cout << "\nView now shows bonus: " << *view;

 }