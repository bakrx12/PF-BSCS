#include <iostream>
using namespace std;

void readArray(int* arr, int n);
void printArray(const int* arr, int n);
void addBonus(int* arr, int n, int bonus);
void findMinMax(const int* arr, int n, int* minV, int* maxV);

int main()
{
    const int size = 5;
    int marks[size];
    int low, high;

    cout << "Enter 5 marks: ";
    readArray(marks, size);

    findMinMax(marks, size, &low, &high);
    cout << "Lowest: " << low << ", Highest: " << high << "\n";

    addBonus(marks, size, 5);
    cout << "After bonus: ";
    printArray(marks, size);
    cout << "\n";

    findMinMax(marks, size, &low, &high);
    cout << "Lowest: " << low << ", Highest: " << high << "\n";

    return 0;
}

void readArray(int* arr, int n)
{
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }
}

void printArray(const int* arr, int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }
}

void addBonus(int* arr, int n, int bonus)
{
    for (int i = 0; i < n; i++)
    {
        arr[i] += bonus;
        if (arr[i] > 100)
        {
            arr[i] = 100;
        }
    }
}

void findMinMax(const int* arr, int n, int* minV, int* maxV)
{
    *minV = arr[0];
    *maxV = arr[0];

    for (int i = 1; i < n; i++)
    {
        if (arr[i] < *minV)
        {
            *minV = arr[i];
        }
        if (arr[i] > *maxV)
        {
            *maxV = arr[i];
        }
    }
}
