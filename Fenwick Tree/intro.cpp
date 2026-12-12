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

    cout << "Enter " << n << " elements:\n";

    for (int i = 0; i < n; i++)
    {
        if (!(cin >> arr[i]))
        {
            cout << "Invalid input.\n";
            return 1;
        }
    }

    cout << "\nOriginal Array:\n";

    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }

    cout << "\n\nPrefix Sums:\n";

    long long prefixSum = 0;

    for (int i = 0; i < n; i++)
    {
        prefixSum += arr[i];
        cout << "Prefix Sum [0 to " << i << "] = " << prefixSum << "\n";
    }

    cout << "\nFenwick Tree Introduction:\n";
    cout << "A Fenwick Tree efficiently supports prefix sum queries.\n";
    cout << "Prefix Sum Query: O(log n)\n";
    cout << "Point Update: O(log n)\n";

    return 0;
}