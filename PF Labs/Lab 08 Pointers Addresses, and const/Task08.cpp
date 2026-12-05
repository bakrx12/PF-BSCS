#include<iostream>
using namespace std;
int main()
{
    int balance = 1000, savings = 5000;
    int* const owner =  &balance;
    int const *viewer = &balance;
    int deposit = 0, withdrawal = 0;

    cout << "Balance: " << *viewer;

    cout << "\nEnter deposit: ";
    cin >> deposit;

    if (deposit < 0)
    cout << "Deposit amount cannot be negative";
    else
    {
        *owner = deposit + *owner;
    }


    cout << "\nBalance: " << *viewer;

    cout << "\nEnter withdrawal: ";
    cin >> withdrawal;
    

    if (withdrawal != 0)
    {
        *owner = *owner - withdrawal;
    }
    else
    {
        cout << "No changes was made to balance!" << *viewer;
    }

    cout << endl << "Balance: " << *viewer;

    viewer = &savings;
    cout << "Savings (via viewer): " << *viewer << endl;


}