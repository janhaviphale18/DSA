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
    int maximumValue;

    cout << "Enter the maximum value: ";

    if (!(cin >> maximumValue) || maximumValue <= 0 || maximumValue > 100000)
    {
        cout << "Invalid maximum value.\n";
        return 1;
    }

    FenwickTree bit;
    bit.initialize(maximumValue);

    int n;

    cout << "Enter the number of initial elements: ";

    if (!(cin >> n) || n < 0 || n > 100000)
    {
        cout << "Invalid number of elements.\n";
        return 1;
    }

    cout << "Enter " << n << " values (1 to " << maximumValue << "):\n";

    for (int i = 0; i < n; i++)
    {
        int value;

        if (!(cin >> value))
        {
            cout << "Invalid input.\n";
            return 1;
        }

        if (value < 1 || value > maximumValue)
        {
            cout << "Value out of range.\n";
            return 1;
        }

        bit.update(value, 1);
    }

    int choice;

    do
    {
        cout << "\n===== Frequency Fenwick Tree =====\n";
        cout << "1. Insert an element\n";
        cout << "2. Delete one occurrence\n";
        cout << "3. Find frequency of a value\n";
        cout << "4. Count elements less than or equal to a value\n";
        cout << "5. Count elements in a value range\n";
        cout << "6. Display frequencies\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice))
        {
            cout << "Invalid input.\n";
            return 1;
        }

        if (choice == 1)
        {
            int value;

            cout << "Enter value to insert: ";

            if (!(cin >> value))
            {
                cout << "Invalid input.\n";
                return 1;
            }

            if (value < 1 || value > maximumValue)
            {
                cout << "Value out of range.\n";
                continue;
            }

            bit.update(value, 1);
            cout << "Element inserted.\n";
        }
        else if (choice == 2)
        {
            int value;

            cout << "Enter value to delete: ";

            if (!(cin >> value))
            {
                cout << "Invalid input.\n";
                return 1;
            }

            if (value < 1 || value > maximumValue)
            {
                cout << "Value out of range.\n";
                continue;
            }

            long long frequency = bit.rangeQuery(value, value);

            if (frequency == 0)
            {
                cout << "Element not present.\n";
            }
            else
            {
                bit.update(value, -1);
                cout << "One occurrence deleted.\n";
            }
        }
        else if (choice == 3)
        {
            int value;

            cout << "Enter value: ";

            if (!(cin >> value))
            {
                cout << "Invalid input.\n";
                return 1;
            }

            if (value < 1 || value > maximumValue)
            {
                cout << "Value out of range.\n";
                continue;
            }

            cout << "Frequency = "
                 << bit.rangeQuery(value, value) << "\n";
        }
        else if (choice == 4)
        {
            int value;

            cout << "Enter value: ";

            if (!(cin >> value))
            {
                cout << "Invalid input.\n";
                return 1;
            }

            if (value < 0 || value > maximumValue)
            {
                cout << "Value out of range.\n";
                continue;
            }

            cout << "Count = " << bit.query(value) << "\n";
        }
        else if (choice == 5)
        {
            int left, right;

            cout << "Enter minimum and maximum values: ";

            if (!(cin >> left >> right))
            {
                cout << "Invalid input.\n";
                return 1;
            }

            if (left < 1 || right > maximumValue || left > right)
            {
                cout << "Invalid range.\n";
                continue;
            }

            cout << "Frequency in range = "
                 << bit.rangeQuery(left, right) << "\n";
        }
        else if (choice == 6)
        {
            cout << "\nValue\tFrequency\n";

            for (int i = 1; i <= maximumValue; i++)
            {
                long long frequency = bit.rangeQuery(i, i);

                if (frequency > 0)
                {
                    cout << i << "\t" << frequency << "\n";
                }
            }
        }
        else if (choice == 7)
        {
            cout << "Program terminated.\n";
        }
        else
        {
            cout << "Invalid choice.\n";
        }

    } while (choice != 7);

    return 0;
}