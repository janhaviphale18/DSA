#include <iostream>
using namespace std;

struct FenwickTree
{
    int n;
    long long tree[100005];

    void build(long long arr[], int size)
    {
        n = size;

        for (int i = 1; i <= n; i++)
        {
            tree[i] = arr[i];
        }

        for (int i = 1; i <= n; i++)
        {
            int parent = i + (i & -i);

            if (parent <= n)
            {
                tree[parent] += tree[i];
            }
        }
    }

    long long query(int index)
    {
        long long sum = 0;

        while (index > 0)
        {
            sum += tree[index];
            index -= index & -index;
        }

        return sum;
    }

    void update(int index, long long value)
    {
        while (index <= n)
        {
            tree[index] += value;
            index += index & -index;
        }
    }
};

int main()
{
    int n;
    long long arr[100005];

    cout << "Enter the number of elements: ";

    if (!(cin >> n) || n <= 0 || n > 100000)
    {
        cout << "Invalid array size.\n";
        return 1;
    }

    cout << "Enter " << n << " elements:\n";

    for (int i = 1; i <= n; i++)
    {
        if (!(cin >> arr[i]))
        {
            cout << "Invalid input.\n";
            return 1;
        }
    }

    FenwickTree bit;
    bit.build(arr, n);

    cout << "\nFenwick Tree after linear construction:\n";

    for (int i = 1; i <= n; i++)
    {
        cout << bit.tree[i] << " ";
    }

    cout << "\n\nPrefix Sums:\n";

    for (int i = 1; i <= n; i++)
    {
        cout << "Prefix Sum [1 to " << i << "] = "
             << bit.query(i) << "\n";
    }

    int index;
    long long increment;

    cout << "\nEnter index for point update: ";

    if (!(cin >> index))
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

    if (index < 1 || index > n)
    {
        cout << "Invalid index.\n";
        return 1;
    }

    bit.update(index, increment);

    cout << "\nUpdated Fenwick Tree:\n";

    for (int i = 1; i <= n; i++)
    {
        cout << bit.tree[i] << " ";
    }

    cout << "\n\nUpdated Prefix Sums:\n";

    for (int i = 1; i <= n; i++)
    {
        cout << bit.query(i) << " ";
    }

    cout << "\n";

    return 0;
}