#include <iostream>
#include <algorithm>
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

    long long frequency(int index)
    {
        return query(index) - query(index - 1);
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

int findRank(long long values[], int size, long long value)
{
    int left = 1;
    int right = size;

    while (left <= right)
    {
        int mid = left + (right - left) / 2;

        if (values[mid] == value)
            return mid;

        if (values[mid] < value)
            left = mid + 1;
        else
            right = mid - 1;
    }

    return -1;
}

int main()
{
    int n;

    long long values[MAX_SIZE + 5];
    long long sorted[MAX_SIZE + 5];

    cout << "Enter the number of initial elements: ";

    if (!(cin >> n) || n <= 0 || n > MAX_SIZE)
    {
        cout << "Invalid number of elements.\n";
        return 1;
    }

    cout << "Enter " << n << " values:\n";

    for (int i = 1; i <= n; i++)
    {
        if (!(cin >> values[i]))
        {
            cout << "Invalid input.\n";
            return 1;
        }

        sorted[i] = values[i];
    }

    sort(sorted + 1, sorted + n + 1);

    int uniqueCount = 0;

    for (int i = 1; i <= n; i++)
    {
        if (i == 1 || sorted[i] != sorted[i - 1])
        {
            sorted[++uniqueCount] = sorted[i];
        }
    }

    FenwickTree bit;
    bit.initialize(uniqueCount);

    for (int i = 1; i <= n; i++)
    {
        int rank = findRank(sorted, uniqueCount, values[i]);
        bit.update(rank, 1);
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

        cout << "\n1. Find Rank\n";
        cout << "2. Find Frequency\n";
        cout << "3. Count Smaller Elements\n";
        cout << "4. Count Greater Elements\n";
        cout << "5. Find K-th Smallest\n";
        cout << "6. Delete Element\n";
        cout << "Enter choice: ";

        if (!(cin >> choice))
        {
            cout << "Invalid input.\n";
            return 1;
        }

        if (choice == 1)
        {
            long long value;

            cout << "Enter value: ";

            if (!(cin >> value))
            {
                cout << "Invalid input.\n";
                return 1;
            }

            int rank = findRank(sorted, uniqueCount, value);

            if (rank == -1 || bit.frequency(rank) == 0)
            {
                cout << "Element not present.\n";
            }
            else
            {
                cout << "Rank of first occurrence = "
                     << bit.query(rank - 1) + 1 << "\n";
            }
        }
        else if (choice == 2)
        {
            long long value;

            cout << "Enter value: ";

            if (!(cin >> value))
            {
                cout << "Invalid input.\n";
                return 1;
            }

            int rank = findRank(sorted, uniqueCount, value);

            if (rank == -1)
            {
                cout << "Frequency = 0\n";
            }
            else
            {
                cout << "Frequency = "
                     << bit.frequency(rank) << "\n";
            }
        }
        else if (choice == 3)
        {
            long long value;

            cout << "Enter value: ";

            if (!(cin >> value))
            {
                cout << "Invalid input.\n";
                return 1;
            }

            int rank = upper_bound(sorted + 1,
                                   sorted + uniqueCount + 1,
                                   value) - sorted - 1;

            cout << "Smaller elements = "
                 << bit.query(rank) << "\n";
        }
        else if (choice == 4)
        {
            long long value;

            cout << "Enter value: ";

            if (!(cin >> value))
            {
                cout << "Invalid input.\n";
                return 1;
            }

            int rank = upper_bound(sorted + 1,
                                   sorted + uniqueCount + 1,
                                   value) - sorted - 1;

            cout << "Greater elements = "
                 << bit.query(uniqueCount) - bit.query(rank)
                 << "\n";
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

            int rank = bit.findKth(k);

            if (rank == -1)
            {
                cout << "Invalid K value.\n";
            }
            else
            {
                cout << "K-th smallest element = "
                     << sorted[rank] << "\n";
            }
        }
        else if (choice == 6)
        {
            long long value;

            cout << "Enter value to delete: ";

            if (!(cin >> value))
            {
                cout << "Invalid input.\n";
                return 1;
            }

            int rank = findRank(sorted, uniqueCount, value);

            if (rank == -1 || bit.frequency(rank) == 0)
            {
                cout << "Element not present.\n";
            }
            else
            {
                bit.update(rank, -1);
                cout << "One occurrence deleted.\n";
            }
        }
        else
        {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}