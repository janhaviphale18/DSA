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
            tree[i] = 0;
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

    long long frequency(int value)
    {
        return query(value) - query(value - 1);
    }

    int findKth(long long k)
    {
        if (k <= 0 || k > query(n))
            return -1;

        int index = 0;
        int step = 1;

        while (step <= n / 2)
            step *= 2;

        while (step > 0)
        {
            int next = index + step;

            if (next <= n && tree[next] < k)
            {
                index = next;
                k -= tree[next];
            }

            step /= 2;
        }

        return index + 1;
    }
};

int main()
{
    int maximumValue;

    cout << "Enter the maximum allowed value: ";

    if (!(cin >> maximumValue) ||
        maximumValue <= 0 || maximumValue > MAX_SIZE)
    {
        cout << "Invalid maximum value.\n";
        return 1;
    }

    FenwickTree bit;
    bit.initialize(maximumValue);

    int n;

    cout << "Enter the number of initial elements: ";

    if (!(cin >> n) || n < 0 || n > MAX_SIZE)
    {
        cout << "Invalid number of elements.\n";
        return 1;
    }

    cout << "Enter elements between 1 and "
         << maximumValue << ":\n";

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

    int operations;

    cout << "\nEnter number of operations: ";

    if (!(cin >> operations) ||
        operations < 0 || operations > MAX_SIZE)
    {
        cout << "Invalid number of operations.\n";
        return 1;
    }

    for (int i = 0; i < operations; i++)
    {
        int choice;

        cout << "\n1. Insert element\n";
        cout << "2. Delete one occurrence\n";
        cout << "3. Find frequency\n";
        cout << "4. Find rank of an element\n";
        cout << "5. Find K-th smallest element\n";
        cout << "6. Count elements in a range\n";
        cout << "7. Display total elements\n";
        cout << "Enter choice: ";

        if (!(cin >> choice))
        {
            cout << "Invalid input.\n";
            return 1;
        }

        if (choice == 1)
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

            if (bit.frequency(value) == 0)
            {
                cout << "Element not found.\n";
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
                 << bit.frequency(value) << "\n";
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

            if (value < 1 || value > maximumValue)
            {
                cout << "Value out of range.\n";
                continue;
            }

            long long smaller = bit.query(value - 1);
            long long equal = bit.frequency(value);

            if (equal == 0)
            {
                cout << "Element is not present.\n";
            }
            else
            {
                cout << "Number of elements smaller than "
                     << value << " = " << smaller << "\n";

                cout << "Rank of " << value
                     << " (first occurrence) = "
                     << smaller + 1 << "\n";

                cout << "Rank of " << value
                     << " (last occurrence) = "
                     << smaller + equal << "\n";
            }
        }
        else if (choice == 5)
        {
            long long k;

            cout << "Enter K: ";

            if (!(cin >> k))
            {
                cout << "Invalid input.\n";
                return 1;
            }

            int answer = bit.findKth(k);

            if (answer == -1)
            {
                cout << "Invalid K value.\n";
            }
            else
            {
                cout << "K-th smallest element = "
                     << answer << "\n";
            }
        }
        else if (choice == 6)
        {
            int left, right;

            cout << "Enter minimum and maximum values: ";

            if (!(cin >> left >> right))
            {
                cout << "Invalid input.\n";
                return 1;
            }

            if (left < 1 || right > maximumValue ||
                left > right)
            {
                cout << "Invalid range.\n";
                continue;
            }

            cout << "Elements in range = "
                 << bit.query(right) - bit.query(left - 1)
                 << "\n";
        }
        else if (choice == 7)
        {
            cout << "Total elements = "
                 << bit.query(maximumValue) << "\n";
        }
        else
        {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}