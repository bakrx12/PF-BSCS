#include <iostream>
using namespace std;

// Function prototypes
void readMarks(int arr[], int size);
int findMax(int arr[], int size);
int findMin(int arr[], int size);
int countPass(int arr[], int size);

int main() {
    const int SIZE = 6;
    int marks[SIZE];

    // Read marks into the array (pass only the array name)
    readMarks(marks, SIZE);

    // Calculate results using the functions
    int highest = findMax(marks, SIZE);
    int lowest = findMin(marks, SIZE);
    int range = highest - lowest;
    int passed = countPass(marks, SIZE);

    // Display output
    cout << "Highest: " << highest << endl;
    cout << "Lowest: " << lowest << endl;
    cout << "Range: " << range << endl;
    cout << "Passed: " << passed << " of " << SIZE << endl;

    return 0;
}

// Reads marks from the user into the array
void readMarks(int arr[], int size) {
    cout << "Enter " << size << " marks: ";
    for (int i = 0; i < size; i++) {
        cin >> arr[i];
    }
}

int findMax(int arr[], int size) {
    int mx = arr[0]; 
    for (int i = 1; i < size; i++) {
        if (arr[i] > mx) {
            mx = arr[i];
        }
    }
    return mx;
}

int findMin(int arr[], int size) {
    int mn = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] < mn) {
            mn = arr[i];
        }
    }
    return mn;
}

int countPass(int arr[], int size) {
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] >= 50) {
            count++;
        }
    }
    return count;
}
