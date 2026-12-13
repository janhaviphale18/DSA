#include <iostream>
using namespace std;

int lowbit(int index)
{
    return index & (-index);
}

int main()
{
    int n;

    cout << "Enter the number of elements: ";

    if (!(cin >> n) || n <= 0 || n > 100000)
    {
        cout << "Invalid array size.\n";
        return 1;
    }

    cout << "\nFenwick Tree Internal Structure:\n\n";

    for (int i = 1; i <= n; i++)
    {
        int start = i - lowbit(i) + 1;
        int end = i;

        cout << "BIT[" << i << "] stores the sum of array indices "
             << start << " to " << end << "\n";
    }

    cout << "\nEnter " << n << " array elements:\n";

    long long arr[100005];

    for (int i = 1; i <= n; i++)
    {
        if (!(cin >> arr[i]))
        {
            cout << "Invalid input.\n";
            return 1;
        }
    }

    cout << "\nFenwick Tree Node Contributions:\n\n";

    for (int i = 1; i <= n; i++)
    {
        int start = i - lowbit(i) + 1;
        long long sum = 0;

        for (int j = start; j <= i; j++)
        {
            sum += arr[j];
        }

        cout << "BIT[" << i << "] = " << sum
             << " (Array indices " << start << " to " << i << ")\n";
    }

    return 0;
}