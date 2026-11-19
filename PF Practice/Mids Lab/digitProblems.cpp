#include<iostream>
using namespace std;

int countDigits(int n)
{
    int count = 0;
    while(n != 0)
    {
        n = n / 10;
        count++;
    }
    return count;
}

int countRepatedDigits(int n, int j)
{
    int temp;
    int count = 0;
    while(n != 0)
    {
        temp = n % 10;

        if (temp == j)
        {
            count++;
        }
        
        n = n / 10;
    }
    return count;
}

int reverseDigit(int n)
{
    int last = 0, temp = 0;
        if (n == 0)
        {
            cout << "0";
        }
    while (n!=0)
    {   

        last = n % 10;
        n /= 10;
        temp = temp*10 + last;
    }
    return temp;
}


int main()
 {
    int n=15515, j;
    cout << n << "\nEnter: ";
    cin >> j;
    cout << countRepatedDigits(n, j);
 }