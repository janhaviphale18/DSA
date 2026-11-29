#include <iostream>
using namespace std;

const int MAX_SIZE = 100000;

int n;
long long arr[MAX_SIZE];
long long tree[2 * MAX_SIZE];

// Build the iterative Segment Tree
void build()
{
    // Store array elements at leaf positions
    for (int i = 0; i < n; i++)
    {
        tree[n + i] = arr[i];
    }

    // Build internal nodes
    for (int i = n - 1; i > 0; i--)
    {
        tree[i] = tree[2 * i] + tree[2 * i + 1];
    }
}

// Find sum in the inclusive range [left, right]
long long rangeSum(int left, int right)
{
    // Convert array indices into tree indices
    left += n;
    right += n;

    long long result = 0;

    while (left <= right)
    {
        // If left is a right child, include it
        if (left % 2 == 1)
        {
            result += tree[left];
            left++;
        }

        // If right is a left child, include it
        if (right % 2 == 0)
        {
            result += tree[right];
            right--;
        }

        // Move to the parent level
        left /= 2;
        right /= 2;
    }

    return result;
}

int main()
{
    cout << "Enter number of elements: ";
    cin >> n;

    if (n <= 0 || n > MAX_SIZE)
    {
        cout << "Invalid array size!" << endl;
        return 0;
    }

    cout << "Enter array elements:" << endl;

    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    build();

    int q;

    cout << "Enter number of queries: ";
    cin >> q;

    if (q < 0)
    {
        cout << "Invalid number of queries!" << endl;
        return 0;
    }

    for (int i = 0; i < q; i++)
    {
        int left, right;

        cout << "Enter left and right indices: ";
        cin >> left >> right;

        if (left < 0 || right >= n || left > right)
        {
            cout << "Invalid range!" << endl;
            continue;
        }

        cout << "Range Sum: "
             << rangeSum(left, right) << endl;
    }

    return 0;
}
