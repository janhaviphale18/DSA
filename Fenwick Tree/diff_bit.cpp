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

    if (!(cin >> n) || n <= 0 || n > MAX_SIZE)
    {
        cout << "Invalid array size.\n";
        return 1;
    }

    long long arr[MAX_SIZE + 5];
    long long difference[MAX_SIZE + 5];

    cout << "Enter " << n << " elements:\n";

    for (int i = 1; i <= n; i++)
    {
        if (!(cin >> arr[i]))
        {
            cout << "Invalid input.\n";
            return 1;
        }
    }

    difference[1] = arr[1];

    for (int i = 2; i <= n; i++)
    {
        difference[i] = arr[i] - arr[i - 1];
    }

    FenwickTree bit;
    bit.initialize(n);

    for (int i = 1; i <= n; i++)
    {
        bit.update(i, difference[i]);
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
        cout << "2. Point Query\n";
        cout << "3. Display Array\n";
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
        else if (choice == 3)
        {
            cout << "\nCurrent Array:\n";

            for (int j = 1; j <= n; j++)
            {
                cout << bit.query(j) << " ";
            }

            cout << "\n";
        }
        else
        {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}