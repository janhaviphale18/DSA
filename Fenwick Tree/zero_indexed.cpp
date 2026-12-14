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
        if (index < 0 || index >= n)
            return;

        index++;

        while (index <= n)
        {
            tree[index] += value;
            index += index & (-index);
        }
    }

    long long prefixSum(int index)
    {
        if (index < 0)
            return 0;

        if (index >= n)
            return prefixSum(n - 1);

        index++;

        long long sum = 0;

        while (index > 0)
        {
            sum += tree[index];
            index -= index & (-index);
        }

        return sum;
    }

    long long rangeSum(int left, int right)
    {
        if (left < 0 || right >= n || left > right)
            return 0;

        return prefixSum(right) - prefixSum(left - 1);
    }

    void display()
    {
        for (int i = 1; i <= n; i++)
        {
            cout << tree[i] << " ";
        }

        cout << "\n";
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

    for (int i = 0; i < n; i++)
    {
        long long value;

        if (!(cin >> value))
        {
            cout << "Invalid input.\n";
            return 1;
        }

        bit.update(i, value);
    }

    cout << "\nFenwick Tree Internal Array:\n";
    bit.display();

    cout << "\nPrefix Sums:\n";

    for (int i = 0; i < n; i++)
    {
        cout << "Prefix Sum [0 to " << i << "] = "
             << bit.prefixSum(i) << "\n";
    }

    int left, right;

    cout << "\nEnter range boundaries (0 to " << n - 1 << "): ";

    if (!(cin >> left >> right))
    {
        cout << "Invalid input.\n";
        return 1;
    }

    if (left < 0 || right >= n || left > right)
    {
        cout << "Invalid range.\n";
        return 1;
    }

    cout << "Range Sum [" << left << ", " << right << "] = "
         << bit.rangeSum(left, right) << "\n";

    int updateIndex;
    long long increment;

    cout << "\nEnter index for point update: ";

    if (!(cin >> updateIndex))
    {
        cout << "Invalid input.\n";
        return 1;
    }

    cout << "Enter value to add: ";

    if (!(cin >> increment))
    {
        cout << "Invalid input.\n";
        return 1;
    }

    if (updateIndex < 0 || updateIndex >= n)
    {
        cout << "Invalid update index.\n";
        return 1;
    }

    bit.update(updateIndex, increment);

    cout << "\nUpdated Fenwick Tree:\n";
    bit.display();

    cout << "\nUpdated Prefix Sums:\n";

    for (int i = 0; i < n; i++)
    {
        cout << bit.prefixSum(i) << " ";
    }

    cout << "\n";

    return 0;
}