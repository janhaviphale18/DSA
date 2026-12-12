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

    cout << "\nInitial Array:\n";

    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }

    cout << "\n\nPrefix Sum Array:\n";

    for (int i = 0; i < n; i++)
    {
        cout << prefix[i] << " ";
    }

    int index;
    long long newValue;

    cout << "\n\nEnter index to update (0 to " << n - 1 << "): ";

    if (!(cin >> index))
    {
        cout << "Invalid input.\n";
        return 1;
    }

    if (index < 0 || index >= n)
    {
        cout << "Invalid index.\n";
        return 1;
    }

    cout << "Enter new value: ";

    if (!(cin >> newValue))
    {
        cout << "Invalid value.\n";
        return 1;
    }

    arr[index] = newValue;

    prefix[0] = arr[0];

    for (int i = 1; i < n; i++)
    {
        prefix[i] = prefix[i - 1] + arr[i];
    }

    cout << "\nUpdated Array:\n";

    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }

    cout << "\n\nUpdated Prefix Sum Array:\n";

    for (int i = 0; i < n; i++)
    {
        cout << prefix[i] << " ";
    }

    cout << "\n\nTime Complexity of rebuilding prefix sums: O(n)\n";

    return 0;
}