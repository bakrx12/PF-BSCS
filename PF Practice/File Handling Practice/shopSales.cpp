#include<iostream>
#include<fstream>
using namespace std;

void readFile(int arr[][], int maxItems)
{
    ifstream read("salesgrid.txt");

    int totalLn = 0;
    int idx = 0;
    while(totalLn < 0 && (read >> arr[maxItems][3] && read.ignore()))
    {
        totalLn++;
        i++;
    }
    read.close();

    return totalLn;
}

int main()
{
    const int maxItems = 50;
    int sales[maxItems][][]
}