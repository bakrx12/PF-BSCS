#include <iostream>
using namespace std;

void readArray(int arr[], int n);          // use arr[i]
int  sum(int* arr, int n);                 // use *(arr + i)
int  countEven(const int* arr, int n);     // use a moving pointer

int main() {
    const int n = 6;
    int nums[n];

    readArray(nums, n);

    cout << "Sum: " << sum(nums, n) << endl;
    cout << "Even numbers: " << countEven(nums, n) << endl;

    return 0;
}

void readArray(int arr[], int n) {
    cout << "Enter " << n << " numbers: ";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
}

int sum(int* arr, int n) {
    int total = 0;
    for (int i = 0; i < n; i++) {
        total += *(arr + i);
    }
    return total;
}

int countEven(const int* arr, int n) {
    int count = 0;
    for (const int* p = arr; p < arr + n; p++) {
        if (*p % 2 == 0) {
            count++;
        }
    }
    return count;
}
