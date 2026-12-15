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

int findRank(long long sorted[], int size, long long value)
{
    int left = 1;
    int right = size;

    while (left <= right)
    {
        int mid = left + (right - left) / 2;

        if (sorted[mid] == value)
            return mid;

        if (sorted[mid] < value)
            left = mid + 1;
        else
            right = mid - 1;
    }

    return -1;
}

int main()
{
    int n;
    long long arr[MAX_SIZE + 5];
    long long sorted[MAX_SIZE + 5];
    int compressed[MAX_SIZE + 5];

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

        sorted[i] = arr[i];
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

    for (int i = 1; i <= n; i++)
    {
        compressed[i] = findRank(sorted, uniqueCount, arr[i]);
    }

    cout << "\nOriginal Array:\n";

    for (int i = 1; i <= n; i++)
    {
        cout << arr[i] << " ";
    }

    cout << "\n\nCompressed Array:\n";

    for (int i = 1; i <= n; i++)
    {
        cout << compressed[i] << " ";
    }

    cout << "\n\nCompression Mapping:\n";

    for (int i = 1; i <= uniqueCount; i++)
    {
        cout << sorted[i] << " -> " << i << "\n";
    }

    FenwickTree bit;
    bit.initialize(uniqueCount);

    for (int i = 1; i <= n; i++)
    {
        bit.update(compressed[i], 1);
    }

    cout << "\nFrequency of Compressed Values:\n";

    for (int i = 1; i <= uniqueCount; i++)
    {
        cout << sorted[i] << " : "
             << bit.query(i) - bit.query(i - 1) << "\n";
    }

    return 0;
}