#include <iostream>
using namespace std;

const int MAX_SIZE = 100000;

struct FenwickTree
{
    int n;
    int tree[MAX_SIZE + 5];

    void initialize(int size)
    {
        n = size;

        for (int i = 0; i <= n; i++)
            tree[i] = 0;
    }

    void update(int index, int value)
    {
        while (index <= n)
        {
            tree[index] += value;
            index += index & (-index);
        }
    }

    int query(int index)
    {
        int sum = 0;

        while (index > 0)
        {
            sum += tree[index];
            index -= index & (-index);
        }

        return sum;
    }

    int findKth(int k)
    {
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
    int n;
    long long k;

    cout << "Enter the number of people: ";

    if (!(cin >> n) || n <= 0 || n > MAX_SIZE)
    {
        cout << "Invalid number of people.\n";
        return 1;
    }

    cout << "Enter the elimination interval: ";

    if (!(cin >> k) || k <= 0)
    {
        cout << "Invalid elimination interval.\n";
        return 1;
    }

    FenwickTree bit;
    bit.initialize(n);

    for (int i = 1; i <= n; i++)
        bit.update(i, 1);

    long long remaining = n;
    long long position = 0;

    cout << "\nElimination Order:\n";

    while (remaining > 1)
    {
        position = (position + (k - 1) % remaining) % remaining;

        int eliminated = bit.findKth(static_cast<int>(position + 1));

        cout << eliminated << " ";

        bit.update(eliminated, -1);

        remaining--;
    }

    int survivor = bit.findKth(1);

    cout << "\n\nSurvivor: " << survivor << "\n";

    return 0;
}