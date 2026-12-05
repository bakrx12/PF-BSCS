#include <iostream>
using namespace std;

int main() {
    int choice, temperature = 30, humidity = 60;
    int *sel = nullptr;

    cout << "Choose Option" << endl
        << "1 | Temperature: " << temperature << endl
        << "2 | Humidity: " << humidity << "\n"
        << "0 | Nothing \n";
    cout << "Enter value to change: ";
    cin >> choice;

    if (choice == 0)
    {
        cout << "\nNothing was changed";
    }

    else if (choice == 1)
    {
        sel = &temperature;

    }
    else if (choice == 2)
    {
        sel = &humidity;
    }

        cout << "\n*sel:\t" << *sel;



    return 0;
}
