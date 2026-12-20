#include <iostream>
using namespace std;

void applyDiscount(int* prices, int n, int percent);   // moving pointer: *p
void printPrices(const int* prices, int n);           // prices[i]

int main() {
    const int n = 5;
    int prices[n] = {1200, 850, 2400, 600, 1500};

    cout << "Before: ";
    printPrices(prices, n);

    applyDiscount(prices, n, 20);

    cout << "After 20% off: ";
    printPrices(prices, n);

    return 0;
}

void applyDiscount(int* prices, int n, int percent) {
    for (int* p = prices; p < prices + n; p++) {
        *p = *p - *p * percent / 100;
    }
}

void printPrices(const int* prices, int n) {
    // comipler error: assignment of read-only location '* prices'
    // prices[0] = 0;

    for (int i = 0; i < n; i++) {
        cout << prices[i] << " ";
    }
    cout << endl;
}
