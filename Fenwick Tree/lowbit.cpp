#include <iostream>
using namespace std;

int lowbit(int n)
{
    return n & (-n);
}

int main()
{
    int n;

    cout << "Enter a positive integer: ";

    if (!(cin >> n) || n <= 0)
    {
        cout << "Invalid input.\n";
        return 1;
    }

    cout << "\nLowbit Values:\n";

    for (int i = 1; i <= n; i++)
    {
        cout << "Lowbit(" << i << ") = " << lowbit(i) << "\n";
    }

    int position;

    cout << "\nEnter a positive integer to examine: ";

    if (!(cin >> position) || position <= 0)
    {
        cout << "Invalid input.\n";
        return 1;
    }

    int value = lowbit(position);

    cout << "\nNumber: " << position << "\n";
    cout << "Lowbit: " << value << "\n";

    cout << "Binary representation of the number: ";

    int bits[32];
    int count = 0;
    int temp = position;

    while (temp > 0)
    {
        bits[count++] = temp % 2;
        temp /= 2;
    }

    for (int i = count - 1; i >= 0; i--)
    {
        cout << bits[i];
    }

    cout << "\nBinary representation of Lowbit: ";

    count = 0;
    temp = value;

    while (temp > 0)
    {
        bits[count++] = temp % 2;
        temp /= 2;
    }

    for (int i = count - 1; i >= 0; i--)
    {
        cout << bits[i];
    }

    cout << "\n";

    return 0;
}