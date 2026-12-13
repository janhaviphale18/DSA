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
        {
            cout << "Invalid range.\n";
            return 0;
        }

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

    cout << "\nEnter the number of range sum queries: ";

    if (!(cin >> queries) || queries < 0 || queries > 100000)
    {
        cout << "Invalid number of queries.\n";
        return 1;
    }

    for (int i = 0; i < queries; i++)
    {
        int left, right;

        cout << "\nEnter left and right indices (1 to " << n << "): ";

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

    return 0;
}