#include <iostream>
using namespace std;

struct FenwickTree
{
    int n;
    long long tree[100005];

    void initialize(int size)
    {
        n = size;

        for (int i = 0; i <= n; i++)
        {
            tree[i] = 0;
        }
    }

    void update(int index, long long value)
    {
        if (index < 1 || index > n)
            return;

        while (index <= n)
        {
            tree[index] += value;
            index += index & (-index);
        }
    }

    long long query(int index)
    {
        long long sum = 0;

        while (index > 0)
        {
            sum += tree[index];
            index -= index & (-index);
        }

        return sum;
    }

    long long rangeQuery(int left, int right)
    {
        if (left < 1 || right > n || left > right)
            return 0;

        return query(right) - query(left - 1);
    }
};

int main()
{
    int n;

    cout << "Enter the number of elements: ";

    if (!(cin >> n) || n <= 0 || n > 100000)
    {
        cout << "Invalid array size.\n";
        return 1;
    }

    FenwickTree bit;
    bit.initialize(n);

    cout << "Enter " << n << " elements (positive, negative or zero):\n";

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

    cout << "\nInitial Array Prefix Sums:\n";

    for (int i = 1; i <= n; i++)
    {
        cout << bit.query(i) << " ";
    }

    cout << "\n";

    int queries;

    cout << "\nEnter number of range sum queries: ";

    if (!(cin >> queries) || queries < 0 || queries > 100000)
    {
        cout << "Invalid number of queries.\n";
        return 1;
    }

    for (int i = 0; i < queries; i++)
    {
        int left, right;

        cout << "\nEnter left and right indices: ";

        if (!(cin >> left >> right))
        {
            cout << "Invalid input.\n";
            return 1;
        }

        if (left < 1 || right > n || left > right)
        {
            cout << "Invalid range.\n";
            continue;
        }

        cout << "Range Sum [" << left << ", " << right << "] = "
             << bit.rangeQuery(left, right) << "\n";
    }

    int index;
    long long value;

    cout << "\nEnter index for point update: ";

    if (!(cin >> index))
    {
        cout << "Invalid input.\n";
        return 1;
    }

    cout << "Enter value to add (can be negative): ";

    if (!(cin >> value))
    {
        cout << "Invalid input.\n";
        return 1;
    }

    if (index < 1 || index > n)
    {
        cout << "Invalid index.\n";
        return 1;
    }

    bit.update(index, value);

    cout << "\nUpdated Prefix Sums:\n";

    for (int i = 1; i <= n; i++)
    {
        cout << bit.query(i) << " ";
    }

    cout << "\n";

    return 0;
}