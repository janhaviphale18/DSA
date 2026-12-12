#include <iostream>
using namespace std;

int main()
{
    int n;

    cout << "Enter the number of elements: ";

    if (!(cin >> n) || n <= 0 || n > 100000)
    {
        cout << "Invalid array size.\n";
        return 1;
    }

    long long arr[100005];
    long long prefix[100005];

    cout << "Enter " << n << " elements:\n";

    for (int i = 0; i < n; i++)
    {
        if (!(cin >> arr[i]))
        {
            cout << "Invalid input.\n";
            return 1;
        }
    }

    prefix[0] = arr[0];

    for (int i = 1; i < n; i++)
    {
        prefix[i] = prefix[i - 1] + arr[i];
    }

    cout << "\nPrefix Sum Array:\n";

    for (int i = 0; i < n; i++)
    {
        cout << prefix[i] << " ";
    }

    int queries;

    cout << "\n\nEnter the number of prefix sum queries: ";

    if (!(cin >> queries) || queries < 0 || queries > 100000)
    {
        cout << "Invalid number of queries.\n";
        return 1;
    }

    for (int i = 0; i < queries; i++)
    {
        int index;

        cout << "\nEnter ending index (0 to " << n - 1 << "): ";

        if (!(cin >> index))
        {
            cout << "Invalid input.\n";
            return 1;
        }

        if (index < 0 || index >= n)
        {
            cout << "Invalid index.\n";
            continue;
        }

        cout << "Prefix Sum from index 0 to " << index
             << " = " << prefix[index] << "\n";
    }

    return 0;
}