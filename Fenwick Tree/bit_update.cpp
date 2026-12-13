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
        {
            cout << "Invalid update index.\n";
            return;
        }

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
};

int main()
{
    int n;
    long long value;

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
        if (!(cin >> value))
        {
            cout << "Invalid input.\n";
            return 1;
        }

        bit.update(i, value);
    }

    cout << "\nInitial Fenwick Tree:\n";

    for (int i = 1; i <= n; i++)
    {
        cout << bit.tree[i] << " ";
    }

    int position;
    long long increment;

    cout << "\n\nEnter index to update (1 to " << n << "): ";

    if (!(cin >> position))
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

    if (position < 1 || position > n)
    {
        cout << "Invalid update index.\n";
        return 1;
    }

    bit.update(position, increment);

    cout << "\nUpdated Fenwick Tree:\n";

    for (int i = 1; i <= n; i++)
    {
        cout << bit.tree[i] << " ";
    }

    cout << "\n\nUpdated Prefix Sums:\n";

    for (int i = 1; i <= n; i++)
    {
        cout << "Prefix Sum [1 to " << i << "] = "
             << bit.query(i) << "\n";
    }

    return 0;
}