#include <iostream>
using namespace std;

int main() {
    int age;
    double cgpa;
    char grade;

    int* pAge = &age;
    double* pCgpa = &cgpa;
    char* pGrade = &grade;

    cout << "Enter age, CGPA, and grade: ";
    cin >> *pAge >> *pCgpa >> *pGrade;

    *pAge += 1;

    if (*pCgpa > 4.0) {
        *pCgpa = 4.0;
    }

    if (*pGrade >= 'a' && *pGrade <= 'z') {
        *pGrade = *pGrade - 32; 
    }

    
    cout << "\nStudent Card\n" << endl;
    cout << "Age:   " << *pAge << endl;
    cout << "CGPA:  " << *pCgpa << endl;
    cout << "Grade: " << *pGrade << endl;

    return 0;
}
