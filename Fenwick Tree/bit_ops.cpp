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

    int choice;

    do
    {
        cout << "\n===== Fenwick Tree Operations =====\n";
        cout << "1. Point Update\n";
        cout << "2. Prefix Sum Query\n";
        cout << "3. Range Sum Query\n";
        cout << "4. Display Fenwick Tree\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice))
        {
            cout << "Invalid input.\n";
            return 1;
        }

        if (choice == 1)
        {
            int index;
            long long value;

            cout << "Enter index: ";

            if (!(cin >> index))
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

            if (index < 1 || index > n)
            {
                cout << "Invalid index.\n";
                continue;
            }

            bit.update(index, value);

            cout << "Point update completed.\n";
        }
        else if (choice == 2)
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

            cout << "Prefix Sum = " << bit.query(index) << "\n";
        }
        else if (choice == 3)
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
                 << bit.rangeQuery(left, right) << "\n";
        }
        else if (choice == 4)
        {
            cout << "Fenwick Tree: ";

            for (int i = 1; i <= n; i++)
            {
                cout << bit.tree[i] << " ";
            }

            cout << "\n";
        }
        else if (choice == 5)
        {
            cout << "Program terminated.\n";
        }
        else
        {
            cout << "Invalid choice.\n";
        }

    } while (choice != 5);

    return 0;
}