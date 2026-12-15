#include <iostream>
#include <climits>
#include <algorithm>
using namespace std;

const int MAX_SIZE = 100000;

struct FenwickTree
{
    int n;
    long long tree[MAX_SIZE + 5];
    long long arr[MAX_SIZE + 5];

    void initialize(int size)
    {
        n = size;

        for (int i = 1; i <= n; i++)
        {
            tree[i] = LLONG_MIN;
            arr[i] = LLONG_MIN;
        }
    }

    void update(int index, long long value)
    {
        if (index < 1 || index > n)
            return;

        if (value < arr[index])
            return;

        arr[index] = value;

        while (index <= n)
        {
            tree[index] = max(tree[index], value);
            index += index & (-index);
        }
    }

    long long prefixMax(int index)
    {
        if (index < 1 || index > n)
            return LLONG_MIN;

        long long result = LLONG_MIN;

        while (index > 0)
        {
            result = max(result, tree[index]);
            index -= index & (-index);
        }

        return result;
    }
};

int main()
{
    int n;

    cout << "Enter the number of elements: ";

    if (!(cin >> n) || n <= 0 || n > MAX_SIZE)
    {
        cout << "Invalid array size.\n";
        return 1;
    }

    FenwickTree bit;
    bit.initialize(n);

    cout << "Enter " << n << " elements:\n";

    for (int i = 1; i <= n; i++)
    {
        long long value;

        if (!(cin >> value))
        {
            cout << "Invalid input.\n";
            return 1;
        }

        bit.update(i, value);
    }

    int queries;

    cout << "\nEnter number of prefix maximum queries: ";

    if (!(cin >> queries) || queries < 0 || queries > MAX_SIZE)
    {
        cout << "Invalid number of queries.\n";
        return 1;
    }

    for (int i = 0; i < queries; i++)
    {
        int index;

        cout << "\nEnter ending index (1 to " << n << "): ";

        if (!(cin >> index))
        {
            cout << "Invalid input.\n";
            return 1;
        }

        if (index < 1 || index > n)
        {
            cout << "Invalid index.\n";
            continue;
        }

        cout << "Maximum from index 1 to " << index
             << " = " << bit.prefixMax(index) << "\n";
    }

    int updateIndex;
    long long newValue;

    cout << "\nEnter index for increasing update: ";

    if (!(cin >> updateIndex))
    {
        cout << "Invalid input.\n";
        return 1;
    }

    cout << "Enter new value: ";

    if (!(cin >> newValue))
    {
        cout << "Invalid input.\n";
        return 1;
    }

    if (updateIndex < 1 || updateIndex > n)
    {
        cout << "Invalid index.\n";
        return 1;
    }

    if (newValue < bit.arr[updateIndex])
    {
        cout << "Only increasing updates are supported.\n";
        return 1;
    }

    bit.update(updateIndex, newValue);

    cout << "\nUpdated Prefix Maximums:\n";

    for (int i = 1; i <= n; i++)
    {
        cout << bit.prefixMax(i) << " ";
    }

    cout << "\n";

    return 0;
}