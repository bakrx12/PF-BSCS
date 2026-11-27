#include<iostream>
using namespace std;

void readTemps(double arr[], int maxDays);
double average(double arr[], int maxDays);
int hottestDay(double arr[], int maxDays);
int countAbove(double arr[], int maxDays, int lim);
void printReport(double arr[], int maxDays);

int main()
{
    const int maxDays = 7;
    double temps[maxDays] = {10.5,87.3,6.1,75.2};
    int limit = 0;

    printReport(temps, maxDays);

    return 0;
}

void readTemps(double arr[], int maxDays)
{
    for (int i = 0; i < maxDays; i ++)
    {
        while(cin >> arr[i] && !(arr[i] >= -10 && arr[i] <= 55))
        {
            cout << "Invalid";
        }
    }
}

double average(double arr[], int maxDays)
{
    int sum = 0;
    for (int i = 0; i < maxDays; i ++)
    {
            sum += arr[i];
    }
    return (sum*1.0/maxDays);
}

int hottestDay(double arr[], int maxDays)
{
    int max = 0;
    for (int i = 0; i < maxDays; i++)
    {
        if (arr[i] >= arr[max])
        {
            max = i;
        }
    }
    return max;
}

int countAbove(double arr[], int maxDays, int lim)
{
    int i = 0;
    int total = 0;
    for(int i = 0; i <maxDays; i++)
    {
        if (i > lim)
        {
            total++;
        }
    }
    return total;
}

void printReport(double arr[], int maxDays)
{
    cout << "Average: " << average(arr, maxDays);
    int hottest = hottestDay(arr, maxDays);
    cout << endl;
    cout << "Hottest day: " << hottest + 1 << " ("<< arr[hottest] <<")";
    cout << endl;
    int abvAvg = 0;
    int heatwave = 0;
    for (int i = 0; i < maxDays; i++)
    {
        if (arr[i] > (average(arr, maxDays)))
        {
            abvAvg++;
        }
        
        if (arr[i] > 40)
        {
            heatwave++;
        }
    }

    cout << "Days above average: " << abvAvg << endl;
    cout << "Heatwave days: " << heatwave << endl;
}
