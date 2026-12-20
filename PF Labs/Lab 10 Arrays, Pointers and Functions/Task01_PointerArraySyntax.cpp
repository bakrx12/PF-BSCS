#include <iostream>
using namespace std;

void printByIndex(const int arr[], int size) {
    cout << "Index:    ";
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

void printByOffset(const int arr[], int size) {
    cout << "Offset:   ";
    for (int i = 0; i < size; i++) {
        cout << *(arr + i) << " ";
    }
    cout << endl;
}

void printByPointer(const int arr[], int size) {
    cout << "Pointer:  ";
    for (const int* p = arr; p < arr + size; p++) {
        cout << *p << " ";
    }
    cout << endl;
}

void printAddresses(const int arr[], int size) {
    for (int i = 0; i < size; i++) {
        cout << "arr + " << i << " = " << (arr + i) << endl;
    }
}

int main() {
    int arr[5] = {12, 7, 25, 3, 18};
    int size = 5;

    // address advance by 4 bytes because sizeof(int) is 4 bytes
    printByIndex(arr, size);
    printByOffset(arr, size);
    printByPointer(arr, size);
    printAddresses(arr, size);

    return 0;
}
