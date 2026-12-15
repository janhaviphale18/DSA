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

    int findKth(long long k)
    {
        if (k <= 0 || k > query(n))
            return -1;

        int index = 0;
        int step = 1;

        while (step * 2 <= n)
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
    int n;

    cout << "Enter the maximum value: ";

    if (!(cin >> n) || n <= 0 || n > MAX_SIZE)
    {
        cout << "Invalid maximum value.\n";
        return 1;
    }

    FenwickTree bit;
    bit.initialize(n);

    int count;

    cout << "Enter the number of elements: ";

    if (!(cin >> count) || count < 0 || count > MAX_SIZE)
    {
        cout << "Invalid number of elements.\n";
        return 1;
    }

    cout << "Enter elements between 1 and " << n << ":\n";

    for (int i = 0; i < count; i++)
    {
        int value;

        if (!(cin >> value))
        {
            cout << "Invalid input.\n";
            return 1;
        }

        if (value < 1 || value > n)
        {
            cout << "Element out of range.\n";
            return 1;
        }

        bit.update(value, 1);
    }

    int queries;

    cout << "\nEnter the number of K-th smallest queries: ";

    if (!(cin >> queries) || queries < 0 || queries > MAX_SIZE)
    {
        cout << "Invalid number of queries.\n";
        return 1;
    }

    for (int i = 0; i < queries; i++)
    {
        long long k;

        cout << "\nEnter K: ";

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
            cout << "The " << k << "-th smallest element = "
                 << answer << "\n";
        }
    }

    return 0;
}