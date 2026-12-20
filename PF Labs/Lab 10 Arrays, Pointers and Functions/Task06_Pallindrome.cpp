#include<iostream>
using namespace std;

bool isPalindrome(const int* first, const int* last)   // first++, last--
{
    while (first < last)
    {
        if (*first != *last)
        {
            return false;
        }
        first++;
        last--;
    }
    return true;
}

int main()
{
    int a[5] = {3, 8, 1, 8, 3};
    int b[6] = {4, 6, 9, 9, 2, 4};

    if (isPalindrome(a, a +4))
    {
        cout << "a reads the both same way";
    }
    else
    {
        cout << "a doesnt read the same way";
    }
    cout << endl;
    if (isPalindrome(b, b+5))
    {
        cout << "b reads the both same way";
    }
    else
    {
        cout << "b doesnt read the same way";
    }
}