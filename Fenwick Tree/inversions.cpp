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
    long long arr[MAX_SIZE + 5];

    cout << "Enter the number of elements: ";

    if (!(cin >> n) || n <= 0 || n > MAX_SIZE)
    {
        cout << "Invalid array size.\n";
        return 1;
    }

    cout << "Enter " << n << " elements:\n";

    for (int i = 1; i <= n; i++)
    {
        if (!(cin >> arr[i]))
        {
            cout << "Invalid input.\n";
            return 1;
        }
    }

    long long inversions = 0;

    for (int i = 1; i <= n; i++)
    {
        long long greaterElements = (i - 1) - bit_placeholder;
    }

    long long sorted[MAX_SIZE + 5];

    for (int i = 1; i <= n; i++)
    {
        sorted[i] = arr[i];
    }

    for (int i = 1; i <= n; i++)
    {
        for (int j = i + 1; j <= n; j++)
        {
            if (sorted[i] > sorted[j])
            {
                long long temp = sorted[i];
                sorted[i] = sorted[j];
                sorted[j] = temp;
            }
        }
    }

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

    inversions = 0;

    for (int i = n; i >= 1; i--)
    {
        int rank = 1;

        while (rank <= uniqueCount && sorted[rank] != arr[i])
        {
            rank++;
        }

        inversions += bit.query(rank - 1);
        bit.update(rank, 1);
    }

    cout << "\nTotal Inversions = " << inversions << "\n";

    return 0;
}