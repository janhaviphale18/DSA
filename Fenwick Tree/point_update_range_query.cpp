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

    long long prefixSum(int index)
    {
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
        return prefixSum(right) - prefixSum(left - 1);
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

    long long arr[100005];

    cout << "Enter " << n << " elements:\n";

    for (int i = 1; i <= n; i++)
    {
        if (!(cin >> arr[i]))
        {
            cout << "Invalid input.\n";
            return 1;
        }

        bit.update(i, arr[i]);
    }

    int operations;

    cout << "\nEnter number of operations: ";

    if (!(cin >> operations) || operations < 0 || operations > 100000)
    {
        cout << "Invalid number of operations.\n";
        return 1;
    }

    for (int i = 0; i < operations; i++)
    {
        int choice;

        cout << "\n1. Point Update\n";
        cout << "2. Range Sum Query\n";
        cout << "Enter choice: ";

        if (!(cin >> choice))
        {
            cout << "Invalid input.\n";
            return 1;
        }

        if (choice == 1)
        {
            int index;
            long long newValue;

            cout << "Enter index to update: ";

            if (!(cin >> index))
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

            if (index < 1 || index > n)
            {
                cout << "Invalid index.\n";
                continue;
            }

            long long difference = newValue - arr[index];

            arr[index] = newValue;

            bit.update(index, difference);

            cout << "Point updated successfully.\n";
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
        else
        {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}