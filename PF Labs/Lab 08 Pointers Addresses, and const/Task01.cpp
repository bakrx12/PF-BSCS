#include<iostream>
using namespace std;

int main()
{
    int age = 19;
    double  cgpa = 3.4;
    int year = 2026;
    
    cout << "Age: " << age << " \t"
                    << "Address: " << &age << " \t"
                    << "Size: "<< sizeof(age)
                    << endl;
    
    cout << "CGPA: " << cgpa << " \t"
                    << "Address: " << &cgpa << " \t"
                    << "Size: " << sizeof(cgpa)
                    << endl;
                
    cout << "Year: " << year << " \t"
                    << "Address: " << &year << " \t"
                    << "Size: " << sizeof(year);
                    
}