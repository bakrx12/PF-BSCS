#include<iostream>
using namespace std;

int total(const int* p, int n)   // use p[i]
{
    int sum = 0;
    for (int i =0; i <n; i++)
    {
        sum += p[i];
    }
    return sum;
}

int main()
{
    const int size = 12;
    int rain[size] = {20, 35, 40, 15, 10, 60, 120, 110, 45, 25, 15, 30};

    //total
    cout << "Total: " << total(rain, size) << " mm";

    cout << "\nJan - Mar: " << total(rain, 3) << " mm";
    cout << "\nApr - Jun: " << total(rain + 3, 3) << " mm";
    cout << "\nJul - Sep: " << total(rain + 6, 3) << " mm";
    cout << "\nOct - Dec: " << total(&rain[9], 3) << " mm";
    
    return 0;
}