#include <iostream>
using namespace std;

const int SIZE = 5;

//given
void inputEmployees(int id[], char type[], int price[], int days[]);
void displayEmployees(int id[], char type[], int price[], int days[]);
void searchEmployee(int id[], char type[], int price[], int days[]);
void updateSalary(int id[], int price[]);
void findHighestSalary(int id[], char type[], int price[], int days[]);

int main()
{
    int id[SIZE];
    char type[SIZE];
    int salary[SIZE];
    int hours[SIZE];

    inputEmployees(id, type, salary, hours);
    displayEmployees(id, type, salary, hours);
    searchEmployee(id, type, salary, hours);
    updateSalary(id, salary);
    findHighestSalary(id, type, salary, hours);

    return 0;
}

void inputEmployees(int id[], char type[], int price[], int days[])
{
    cout << "Enter details of " << SIZE << " employees:\n";
    for (int i = 0; i < SIZE; i++)
    {
        cout << "Employee " << (i + 1) << ":\n";
        cout << "Employee ID: ";
        cin >> id[i];

        cout << "Employee Type (P/C/I): ";
        cin >> type[i];

        cout << "Monthly Salary: ";
        cin >> price[i];

        cout << "Working Hours: ";
        cin >> days[i];
        cout << endl;
    }
}

// 2. Display all employee records
void displayEmployees(int id[], char type[], int price[], int days[])
{
    cout << "===== ALL EMPLOYEE RECORDS =====\n";
    for (int i = 0; i < SIZE; i++)
    {
        cout << id[i] << " "
             << type[i] << " "
             << price[i] << " "
             << days[i] << endl;
    }
    cout << endl;
}

void searchEmployee(int id[], char type[], int price[], int days[])
{
    int searchID;
    bool found = false;

    cout << "===== SEARCH EMPLOYEE =====\n";
    cout << "Enter Employee ID: ";
    cin >> searchID;

    for (int i = 0; i < SIZE; i++)
    {
        if (id[i] == searchID)
        {
            cout << "Employee Found!\n";
            cout << "ID: " << id[i]
                 << " Type: " << type[i]
                 << " Salary: " << price[i]
                 << " Working Hours: " << days[i] << "\n\n";
            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "Employee not found!\n\n";
    }
}

void updateSalary(int id[], int price[])
{
    int searchID;
    bool found = false;

    cout << "===== UPDATE SALARY =====\n";
    cout << "Enter Employee ID: ";
    cin >> searchID;

    for (int i = 0; i < SIZE; i++)
    {
        if (id[i] == searchID)
        {
            cout << "Enter New Salary: ";
            cin >> price[i];
            cout << "Salary updated successfully!\n\n";
            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "Employee not found!\n\n";
    }
}

void findHighestSalary(int id[], char type[], int price[], int days[])
{
    int maxIndex = 0;

    for (int i = 1; i < SIZE; i++)
    {
        if (price[i] > price[maxIndex])
        {
            maxIndex = i;
        }
    }

    cout << "===== HIGHEST SALARY =====\n";
    cout << "Employee ID: " << id[maxIndex] << endl;
    cout << "Employee Type: " << type[maxIndex] << endl;
    cout << "Highest Salary: " << price[maxIndex] << endl;
}
