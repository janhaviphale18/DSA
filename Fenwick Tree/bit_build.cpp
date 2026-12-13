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
    bit.initialize(n);

    for (int i = 1; i <= n; i++)
    {
        bit.update(i, arr[i]);
    }

    cout << "\nFenwick Tree Array:\n";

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

    return 0;
}