#include <iostream>
#include <fstream>
using namespace std;

int main()
{
    const int size = 15;
    char sep;

    //med txt
    int medID[size];
    int medQty[size];
    int medCount = 0; 

    //dlvr txt
    int dlvID[size];
    int dlvQty[size];
    int dlvCount = 0; 

    ifstream readMeds("medicines.txt");
    if (!readMeds)
    {
        cout << "No file found";
    }
    else
    {
        while (!readMeds.eof() && medCount < size)
        {
            readMeds.ignore(100, 'M');
            readMeds >> medID[medCount] >> sep >> medQty[medCount];
            readMeds.ignore(100, '|');

            if (!readMeds.fail())
            {
                medCount++;
            }
        }
    }
    readMeds.close();

    ifstream readDlvr("deliveries.txt");
    if (!readDlvr)
    {
        cout << "No file found";
    }
    else
    {
        while (!readDlvr.eof() && dlvCount < size)
        {
            readDlvr.ignore(100, 'M');
            readDlvr >> dlvID[dlvCount] >> sep >> dlvQty[dlvCount];
            readDlvr.ignore(100, '|');

            if (!readDlvr.fail())
            {
                if (dlvQty[dlvCount] > 0) // Ignore negative deliveries (-20)
                {
                    dlvCount++;
                }
            }
            else
            {
                readDlvr.clear();          // Unfreeze stream on "abc"
                readDlvr.ignore(100, '|'); // Skip past invalid record
            }
        }
    }
    readDlvr.close();

    // 1. Add all matching deliveries to medQty
    for (int i = 0; i < medCount; i++)
    {
        for (int j = 0; j < dlvCount; j++)
        {
            if (medID[i] == dlvID[j])
            {
                medQty[i] += dlvQty[j];
            }
        }
    }

    // 2. Sort medicines in ascending order (M1 -> M7)
    for (int i = 0; i < medCount - 1; i++)
    {
        for (int j = 0; j < medCount - i - 1; j++)
        {
            if (medID[j] > medID[j + 1])
            {
                swap(medID[j], medID[j + 1]);
                swap(medQty[j], medQty[j + 1]);
            }
        }
    }

    // 3. Write final totals to file
    ofstream updateStocks("updated_medicines.txt");
    for (int i = 0; i < medCount; i++)
    {
        updateStocks << "M" << medID[i] << "@" << medQty[i] << "|  ";
        cout << "M" << medID[i] << "@" << medQty[i] << "|  ";
    }
    updateStocks.close();

    return 0;
}
