#include<iostream>
#include<fstream>
#include<cstring>
using namespace std;

/*

1. Read the valid records from logs.txt into 1D arrays (maximum 15 records).
2. Find any record whose value appears only once (unique values) AND has
    a price greater than 50.0. Write those records to filtered.txt in the format:
    Code-Unit: Value ($Price).
3. Print all repeated values (regardless of price) on the console.

*/

int main()
{
    const int maxRecords = 15; 
    const int maxCode = 4;

    ifstream read("logs.txt");
    ofstream write("filtered.txt");

    if(!read)
    {
        cout << "Error!";
    }

    char temp[maxCode];
    char code[maxRecords][maxCode];
    int unitLetter[maxRecords];
    char sep;
    double price[maxRecords];

    int i = 0;
    while(i < maxRecords && (read.getline(temp, maxCode, '@')))
    {
        if (temp[0] == 'X')
        {
            break;
        }

        read >> unitLetter[i];
        read >> sep;
        read >> price[i];
        read.ignore();
        strcpy(code[i], temp);
        i++;
    }

    read.close();

    for (int j = 0; j < i; j++)
    {
        int match = 0;
        for (int k = 0; k < i; k++)
        {
            if (unitLetter[j] == unitLetter[k])
            {
                match++;
            }
        }

            if (match > 1)
            {
                cout << "Repeated: " << code[j][0] << code[j][2] << " - " << unitLetter[j] << endl;
            }
            else if (match == 1 && price[j] > 50.0)
            {
                write << code[j][0] << " " << unitLetter[j];
            }       
        
        
    }
    
    write.close();
}
