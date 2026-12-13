#include <iostream>
using namespace std;

int main()
{
    int n;

    cout << "Enter a positive integer: ";

    if (!(cin >> n) || n <= 0)
    {
        cout << "Invalid input.\n";
        return 1;
    }

    cout << "\nBinary Representation of " << n << ":\n";

    int number = n;
    int binary[32];
    int count = 0;

    while (number > 0)
    {
        binary[count++] = number % 2;
        number /= 2;
    }

    for (int i = count - 1; i >= 0; i--)
    {
        cout << binary[i];
    }

    cout << "\n\nLeast Significant Set Bit:\n";

    int lowbit = n & -n;

    cout << "Decimal Value: " << lowbit << "\n";

    cout << "Binary Value: ";

    number = lowbit;
    int bits[32];
    int size = 0;

    while (number > 0)
    {
        bits[size++] = number % 2;
        number /= 2;
    }

    for (int i = size - 1; i >= 0; i--)
    {
        cout << bits[i];
    }

    cout << "\n\nSet Bit Positions (0-based):\n";

    for (int i = 0; i < count; i++)
    {
        if ((n >> i) & 1)
        {
            cout << i << " ";
        }
    }

    cout << "\n";

    return 0;
}