#include<iostream>
using namespace std;

int count(int n)
{
    int count = 0;
    while (n!= 0)
    {
        n /=10;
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
    int last = 0, reverse = 0;
    while (n!=0)
    {   
        last = n%10;
        reverse = reverse*10 + last;
        n/=10;
    }
    return reverse;
}


int power(int n, int pw) {
    int temp = 1;
    for (int i = 0; i < pw; i++)
    {
        temp *= n;
    }
    return temp;
}
//armstrong or prime

bool isPrime(int n)
{
    if (n < 2)
    {
        return false;
    }
    else
    {
        for (int i = 2; i <n; i++)
        {
            for (int j =2; j*j <= n ; j++)
            {
                if (n%j == 0)
                {
                    return false;
                }
            }
        }
        return true;
    }
}

bool isArmStrong(int n)
{
    int digit = count(n);
    int temp = n;
    int sum = 0;
    while (temp!=0)
    {
        sum += power(temp%10, digit);
        temp /= 10;
    }

    if (n == sum) return true;
    else return false; 
}

int main()
 {
    int n=1523, j;
    cout << n << "\nEnter: ";
    if (isArmStrong(n)){
    cout << reverseDigit(n);}
 }