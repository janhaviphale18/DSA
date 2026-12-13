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
        if (index < 0 || index > n)
        {
            cout << "Invalid query index.\n";
            return 0;
        }

        long long sum = 0;

        while (index > 0)
        {
            sum += tree[index];
            index -= index & (-index);
        }

        return sum;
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

    cout << "\nEnter number of prefix sum queries: ";

    if (!(cin >> queries) || queries < 0 || queries > 100000)
    {
        cout << "Invalid number of queries.\n";
        return 1;
    }

    for (int i = 0; i < queries; i++)
    {
        int index;

        cout << "\nEnter ending index (0 to " << n << "): ";

        if (!(cin >> index))
        {
            cout << "Invalid input.\n";
            return 1;
        }

        if (index < 0 || index > n)
        {
            cout << "Invalid query index.\n";
            continue;
        }

        cout << "Prefix Sum [1 to " << index << "] = "
             << bit.query(index) << "\n";
    }

    return 0;
}