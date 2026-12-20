#include <iostream>
#include <fstream>
using namespace std;

int readFile(int* arr, int capacity) // arr[i]; -1 if no file
{
    ifstream read("readings.txt");
    if (!read)
    {
        return -1;
    }

    int count = 0;
    while (count < capacity && read >> arr[count])
    {
        count++;
    }
    return count;
}

void monthlyUsage(const int* readings, int* used, int n) // *(readings + i)
{
    for (int i = 0; i < n - 1; i++)
    {
        *(used + i) = *(readings + i + 1) - *(readings + i);
    }
}

int writeBill(const int* used, int n, int rate) // moving pointer
{
    ofstream out("bill.txt");
    int totalUnits = 0;
    int month = 1;

    for (const int* p = used; p < used + n; p++)
    {
        int cost = (*p) * rate;
        out << "Month " << month << ": " << *p << " units -> Rs " << cost << endl;
        totalUnits += *p;
        month++;
    }

    out << "Total Units: " << totalUnits << endl;
    out << "Total Bill: Rs " << totalUnits * rate << endl;

    return totalUnits;
}

int main()
{
    const int maxReadings = 13;
    const int rate = 25;
    int readings[maxReadings];
    int used[maxReadings - 1];

    int n = readFile(readings, maxReadings);

    if (n == -1)
    {
        cout << "Could not open readings.txt." << endl;
        return 1;
    }

    if (n < 2)
    {
        cout << "Need at least 2 readings." << endl;
        return 0;
    }

    monthlyUsage(readings, used, n);
    int totalUnits = writeBill(used, n - 1, rate);

    cout << "Months billed: " << n - 1 << endl;
    cout << "Total units: " << totalUnits << endl;
    cout << "Total bill: Rs " << totalUnits * rate << endl;

    return 0;
}