/*
 * Name       : AbuBakr Aslam
 * Reg No     : L1S26BSCS0052
 * Assignment : 03 - Pointers
 * Question   : Q4 - Price Window
 */

#include <iostream>
#include <fstream>
using namespace std;

int windowSum(const int* start, int len);

const int* highest(const int* first, const int* last);

int main()
{
    int w;
    const int maxPrices = 60;
    int prices[maxPrices];

    ifstream readPrices("prices.txt");
    if (!readPrices)
    {
        cout << "prices.txt not found!" << endl;
        return 0;
    }

    if (!(readPrices >> w) || w <= 0)
    {
        cout << "Invalid window size!" << endl;
        return 0;
    }

    int n = 0;
    while (n < maxPrices && readPrices >> prices[n])
    {
        n++;
    }
    readPrices.close();

    if (n < w)
    {
        cout << "Not enough prices!" << endl;
        return 0;
    }

    ofstream outWindows("windows.txt");

    int bestSum = 0;
    int bestStart = 0;

    for (int k = 0; k <= n - w; k++)
    {
        int currentSum = windowSum(prices + k, w);
        outWindows << "Days " << (k + 1) << "-" << (k + w) << ": " << currentSum << endl;

        if (k == 0 || currentSum > bestSum)
        {
            bestSum = currentSum;
            bestStart = k;
        }
    }
    outWindows.close();

    const int* maxPtr = highest(prices, prices + n - 1);
    int maxDay = (maxPtr - prices) + 1;

    cout << "Days read: " << n << endl;
    cout << "Window size: " << w << endl;
    cout << "Best window: days " << (bestStart + 1) << "-" << (bestStart + w)
         << ", total " << bestSum << endl;
    cout << "Average in best window: " << static_cast<double>(bestSum) / w << endl;
    cout << "Highest price: " << *maxPtr << " on day " << maxDay << endl;

    return 0;
}

int windowSum(const int* start, int len)
{
    int sum = 0;
    for (const int* p = start; p < start + len; p++)
    {
        sum += *p;
    }
    return sum;
}

const int* highest(const int* first, const int* last)
{
    const int* best = first;
    for (const int* p = first + 1; p <= last; p++)
    {
        if (*p > *best)
        {
            best = p;
        }
    }
    return best;
}