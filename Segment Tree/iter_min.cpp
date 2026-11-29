#include <iostream>
#include <climits>
#include <algorithm>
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

    // Build internal nodes using minimum
    for (int i = n - 1; i > 0; i--)
    {
        tree[i] = min(tree[2 * i], tree[2 * i + 1]);
    }
}

// Find minimum in the inclusive range [left, right]
long long rangeMin(int left, int right)
{
    // Convert array indices into tree indices
    left += n;
    right += n;

    long long result = LLONG_MAX;

    while (left <= right)
    {
        // Include left node if it is a right child
        if (left % 2 == 1)
        {
            result = min(result, tree[left]);
            left++;
        }

        // Include right node if it is a left child
        if (right % 2 == 0)
        {
            result = min(result, tree[right]);
            right--;
        }

        // Move to parent level
        left /= 2;
        right /= 2;
    }

    return result;
}

// Display original array
void displayArray()
{
    cout << "Array: ";

    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }

    cout << endl;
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

    cout << "\n";
    displayArray();

    int q;

    cout << "\nEnter number of queries: ";
    cin >> q;

    if (q < 0)
    {
        cout << "Invalid number of queries!" << endl;
        return 0;
    }

    for (int i = 0; i < q; i++)
    {
        int left, right;

        cout << "\nEnter left and right indices: ";
        cin >> left >> right;

        if (left < 0 || right >= n || left > right)
        {
            cout << "Invalid range!" << endl;
            continue;
        }

        cout << "Minimum in range: "
             << rangeMin(left, right) << endl;
    }

    return 0;
}
