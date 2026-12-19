#include<iostream>
using namespace std;

void   printArray(const int* arr, int n);
double average(const int* arr, int n);

int main()
{
    const int size = 6;
    int temps[size] = {31, 34, 29, 36, 33, 30};
    cout << "Temperatures: ";
    printArray(temps, size);
    cout << "\nAverage: " << average(temps, size);
}

void   printArray(const int* arr, int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }
}

double average(const int* arr, int n)
{
    double sum = 0, avg = 0;
    for (int i = 0; i < n; i++)
    {
        sum += arr[i];
    }
        avg = sum*1.0 / n;
        
    return avg;
}