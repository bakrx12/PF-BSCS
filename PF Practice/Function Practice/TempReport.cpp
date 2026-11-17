#include <iostream>
#include <iomanip>
using namespace std;

void readTemps(double arr[], int size);
double getAvg(const double arr[], int size);
double hottestDay(const double arr[], int size);
double countAbove(const double arr[], int size);
void displayReport(const double arr[], int size);

int main()
{
    const int size = 7;
    double temps[size];
    readTemps(temps, size);
    displayReport(temps, size);

    return 0;
}
void readTemps(double arr[], int size)
{
    cout << "Enter the highest temperature for each of the 7 days (-10 to 55):" << endl;
    for (int i = 0; i < size; i++) {
        do {
            cout << "Day " << (i + 1) << ": ";
            cin >> arr[i];
            if (!(arr[i] >= -10 && arr[i] <= 55)) {
                cout << "Invalid temperature! " << endl;
            }
        } while (!(arr[i] >= -10 && arr[i] <= 55));
    }
}

double getAvg(const double arr[], int size)
{
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum / size;
}

double hottestDay(const double arr[], int size)
{
    double highest = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > highest) {
            highest = arr[i];
        }
    }
    return highest;
}

double countAbove(const double arr[], int size)
{
    double lowest = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] < lowest) {
            lowest = arr[i];
        }
    }
    return lowest;
}

void displayReport(const double arr[], int size)
{
    cout << fixed << setprecision(2);
    for (int i = 0; i < size; i++) {
        cout << endl<< "Day " << (i + 1) << ": " << arr[i] << " C" << endl;
    }
    cout << endl <<  "Average Temperature: " << getAvg(arr, size) << " C" << endl;
    cout << "Highest Temperature: " << hottestDay(arr, size) << " C" << endl;
    cout << "Lowest Temperature: " << countAbove(arr, size) << " C" << endl;
}