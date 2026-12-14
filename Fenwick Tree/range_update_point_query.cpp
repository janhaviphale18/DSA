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

    cout << "\nEnter the number of operations: ";

    if (!(cin >> queries) || queries < 0 || queries > 100000)
    {
        cout << "Invalid number of operations.\n";
        return 1;
    }

    for (int i = 0; i < queries; i++)
    {
        int choice;

        cout << "\n1. Range Addition\n";
        cout << "2. Point Query\n";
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

            bit.update(left, value);

            if (right < n)
            {
                bit.update(right + 1, -value);
            }

            cout << "Range updated successfully.\n";
        }
        else if (choice == 2)
        {
            int index;

            cout << "Enter index: ";

            if (!(cin >> index))
            {
                cout << "Invalid input.\n";
                return 1;
            }

            if (index < 1 || index > n)
            {
                cout << "Invalid index.\n";
                continue;
            }

            cout << "Value at index " << index
                 << " = " << bit.query(index) << "\n";
        }
        else
        {
            cout << "Invalid choice.\n";
        }
    }

    cout << "\nFinal Array:\n";

    for (int i = 1; i <= n; i++)
    {
        cout << bit.query(i) << " ";
    }

    cout << "\n";

    return 0;
}