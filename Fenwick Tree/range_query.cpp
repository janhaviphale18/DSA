#include <iostream>
using namespace std;

const int MAX_SIZE = 100000;

struct FenwickTree
{
    int n;
    long long tree[MAX_SIZE + 5];

    void initialize(int size)
    {
        n = size;

        for (int i = 0; i <= n + 1; i++)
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

struct RangeFenwickTree
{
    int n;
    FenwickTree bit1, bit2;

    void initialize(int size)
    {
        n = size;
        bit1.initialize(n);
        bit2.initialize(n);
    }

    void rangeUpdate(int left, int right, long long value)
    {
        bit1.update(left, value);
        bit2.update(left, value * (left - 1));

        if (right < n)
        {
            bit1.update(right + 1, -value);
            bit2.update(right + 1, -value * right);
        }
    }

    long long prefixSum(int index)
    {
        if (index <= 0)
            return 0;

        long long sum1 = bit1.query(index);
        long long sum2 = bit2.query(index);

        return sum1 * index - sum2;
    }

    long long rangeSum(int left, int right)
    {
        return prefixSum(right) - prefixSum(left - 1);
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

    RangeFenwickTree bit;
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

        bit.rangeUpdate(i, i, value);
    }

    int operations;

    cout << "\nEnter number of operations: ";

    if (!(cin >> operations) || operations < 0 || operations > MAX_SIZE)
    {
        cout << "Invalid number of operations.\n";
        return 1;
    }

    for (int i = 0; i < operations; i++)
    {
        int choice;

        cout << "\n1. Range Update\n";
        cout << "2. Range Sum Query\n";
        cout << "3. Prefix Sum Query\n";
        cout << "Enter choice: ";

        if (!(cin >> choice))
        {
            cout << "Invalid input.\n";
            return 1;
        }

        if (choice == 1)
        {
            int left, right;
            long long value;

            cout << "Enter left and right indices: ";

            if (!(cin >> left >> right))
            {
                cout << "Invalid input.\n";
                return 1;
            }

            cout << "Enter value to add: ";

            if (!(cin >> value))
            {
                cout << "Invalid input.\n";
                return 1;
            }

            if (left < 1 || right > n || left > right)
            {
                cout << "Invalid range.\n";
                continue;
            }

            bit.rangeUpdate(left, right, value);

            cout << "Range updated successfully.\n";
        }
        else if (choice == 2)
        {
            int left, right;

            cout << "Enter left and right indices: ";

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

            cout << "Range Sum = "
                 << bit.rangeSum(left, right) << "\n";
        }
        else if (choice == 3)
        {
            int index;

            cout << "Enter ending index: ";

            if (!(cin >> index))
            {
                cout << "Invalid input.\n";
                return 1;
            }

            if (index < 0 || index > n)
            {
                cout << "Invalid index.\n";
                continue;
            }

            cout << "Prefix Sum = "
                 << bit.prefixSum(index) << "\n";
        }
        else
        {
            cout << "Invalid choice.\n";
        }
    }

    cout << "\nFinal Array:\n";

    for (int i = 1; i <= n; i++)
    {
        cout << bit.rangeSum(i, i) << " ";
    }

    cout << "\n";

    return 0;
}