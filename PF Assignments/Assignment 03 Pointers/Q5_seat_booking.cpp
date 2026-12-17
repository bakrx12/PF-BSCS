/*
 * Name       : AbuBakr Aslam
 * Reg No     : L1S26BSCS0052
 * Assignment : 03 - Pointers
 * Question   : Q5 - Seat Booking
 */

#include <iostream>
#include <fstream>
using namespace std;

// row[i]
void loadSeats(int* row, int n);

// moving pointer, no [ ]
void saveSeats(const int* row, int n);

// *(first + i), no [ ]
bool allSame(const int* first, int count, int value);

// moving pointer, no [ ]
void markSeats(int* first, int count, int value);

// *(row + i), no [ ]
int  countFree(const int* row, int n);

int main()
{
    const int n = 20;
    int row[n];
    loadSeats(row, n);

    int choice = 0;
    while (choice != 5)
    {
        cout << "===== Seat Booking =====" << endl;
        cout << "1. Show seats" << endl;
        cout << "2. Book seats" << endl;
        cout << "3. Cancel seats" << endl;
        cout << "4. Count free seats" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1)
        {
            cout << "Seats: ";
            for (int i = 0; i < n; i++)
            {
                if (row[i] == 1)
                    cout << 'X';
                else
                    cout << '.';
            }
            cout << endl;
        }
        else if (choice == 2)
        {
            int start, count;
            cout << "Enter first seat and how many: ";
            cin >> start >> count;

            if (start < 1 || count < 1 || start + count - 1 > n)
            {
                cout << "Invalid seats!" << endl;
            }
            else if (!allSame(row + start - 1, count, 0))
            {
                cout << "Seats not available!" << endl;
            }
            else
            {
                markSeats(row + start - 1, count, 1);
                saveSeats(row, n);
                cout << "Booked seats " << start << " to " << (start + count - 1) << "." << endl;
            }
        }
        else if (choice == 3)
        {
            int start, count;
            cout << "Enter first seat and how many: ";
            cin >> start >> count;

            if (start < 1 || count < 1 || start + count - 1 > n)
            {
                cout << "Invalid seats!" << endl;
            }
            else if (!allSame(row + start - 1, count, 1))
            {
                cout << "Those seats are not all booked!" << endl;
            }
            else
            {
                markSeats(row + start - 1, count, 0);
                saveSeats(row, n);
                cout << "Cancelled seats " << start << " to " << (start + count - 1) << "." << endl;
            }
        }
        else if (choice == 4)
        {
            cout << "Free seats: " << countFree(row, n) << endl;
        }
        else if (choice == 5)
        {
            cout << "Goodbye!" << endl;
        }
        else
        {
            cout << "Invalid choice!" << endl;
        }
    }

    return 0;
}

void loadSeats(int* row, int n)
{
    for (int i = 0; i < n; i++)
    {
        row[i] = 0;
    }

    ifstream inFile("seats.txt");
    if (inFile)
    {
        for (int i = 0; i < n; i++)
        {
            inFile >> row[i];
        }
        inFile.close();
    }
}

void saveSeats(const int* row, int n)
{
    ofstream outFile("seats.txt");
    for (const int* p = row; p < row + n; p++)
    {
        outFile << *p << " ";
    }
    outFile.close();
}

bool allSame(const int* first, int count, int value)
{
    for (int i = 0; i < count; i++)
    {
        if (*(first + i) != value)
        {
            return false;
        }
    }
    return true;
}

void markSeats(int* first, int count, int value)
{
    for (int* p = first; p < first + count; p++)
    {
        *p = value;
    }
}

int countFree(const int* row, int n)
{
    int freeCount = 0;
    for (int i = 0; i < n; i++)
    {
        if (*(row + i) == 0)
        {
            freeCount++;
        }
    }
    return freeCount;
}
