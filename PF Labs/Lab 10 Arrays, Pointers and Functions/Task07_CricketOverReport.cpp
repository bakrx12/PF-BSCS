#include <iostream>
using namespace std;

/*Q7. (Cricket Over Report) [Medium]
    Read the runs scored in each of 10 overs. Print the total, the powerplay total
    (overs 1 – 6), the total of the last 4 overs, and the best over with its runs.

RULES:
    Get the last 4 overs with total(runs + 6, 4). bestOver returns a pointer,
    not an index: in main(), turn it into an over number with (best - runs) + 1
    In the case of tie, keep the earlier over. (don't use >=)

HINT:

    Start with const int* best = runs; and move it
    with best = p; whenever *p is larger than *best.
*/

void readRuns(int* runs, int n)                  // runs[i]
{
    cout << "Runs in 10 overs: ";
    for (int i = 0; i < n; i++)
    {
        cin >> runs[i];
    }
}

int total(const int* runs, int n)                // *(runs + i)
{
    int sum = 0;
    for (int i = 0; i < n; i++)
    {
        sum += *(runs + i);
    }
    return sum;
}

const int* bestOver(const int* runs, int n)      // moving pointer
{
    const int* best = runs;
    for (const int* p = runs + 1; p < runs + n; p++)
    {
        if (*p > *best){
            best = p;
        }
    }
    return best;
}

int main()
{
    const int maxOvers = 10;
    int runs[maxOvers];

    readRuns(runs, maxOvers);

    const int* best = bestOver(runs, maxOvers);

    cout << "Total: " << total(runs, maxOvers) << endl;
    cout << "Powerplay (overs 1-6): " << total(runs, 6) << endl;
    cout << "Last 4 overs: " << total(runs + 6, 4) << endl;
    cout << "Best over: " << (best - runs) + 1 << " with " << *best << " runs" << endl;

    return 0;
}
