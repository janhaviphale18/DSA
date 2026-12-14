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

    long long getValue(int index)
    {
        return query(index) - query(index - 1);
    }

    void assign(int index, long long newValue)
    {
        long long currentValue = getValue(index);
        long long difference = newValue - currentValue;

        update(index, difference);
    }

    long long rangeQuery(int left, int right)
    {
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

    int queries;

    cout << "\nEnter number of assignment operations: ";

    if (!(cin >> queries) || queries < 0 || queries > 100000)
    {
        cout << "Invalid number of operations.\n";
        return 1;
    }

    for (int i = 0; i < queries; i++)
    {
        int index;
        long long newValue;

        cout << "\nEnter index to assign (1 to " << n << "): ";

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

        bit.assign(index, newValue);

        cout << "Updated value at index " << index
             << " = " << bit.getValue(index) << "\n";

        cout << "Current array: ";

        for (int j = 1; j <= n; j++)
        {
            cout << bit.getValue(j) << " ";
        }

        cout << "\n";
    }

    cout << "\nFinal Prefix Sums:\n";

    for (int i = 1; i <= n; i++)
    {
        cout << bit.query(i) << " ";
    }

    cout << "\n";

    return 0;
}