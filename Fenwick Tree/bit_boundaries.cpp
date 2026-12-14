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
        if (index < 0 || index > n)
            return 0;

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

    cout << "\nBoundary Prefix Queries:\n";

    cout << "Prefix Sum at index 0 = " << bit.query(0) << "\n";
    cout << "Prefix Sum at index 1 = " << bit.query(1) << "\n";
    cout << "Prefix Sum at index n = " << bit.query(n) << "\n";
    cout << "Prefix Sum at index n+1 = " << bit.query(n + 1) << "\n";

    cout << "\nBoundary Range Queries:\n";

    cout << "First element = " << bit.rangeQuery(1, 1) << "\n";
    cout << "Last element = " << bit.rangeQuery(n, n) << "\n";
    cout << "Entire array = " << bit.rangeQuery(1, n) << "\n";

    cout << "\nInvalid Range Tests:\n";

    cout << "Range [0, 2] = " << bit.rangeQuery(0, 2) << "\n";
    cout << "Range [2, n+1] = " << bit.rangeQuery(2, n + 1) << "\n";
    cout << "Range [3, 2] = " << bit.rangeQuery(3, 2) << "\n";

    return 0;
}