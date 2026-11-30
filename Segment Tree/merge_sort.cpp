#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

const int MAX_SIZE = 100000;

int n;

long long arr[MAX_SIZE];

vector<long long> tree[4 * MAX_SIZE];

// Build the Merge Sort Tree
void build(int index, int start, int end)
{
    // Leaf node
    if (start == end)
    {
        tree[index].push_back(arr[start]);
        return;
    }

    int mid = start + (end - start) / 2;

    // Build left and right children
    build(2 * index, start, mid);
    build(2 * index + 1, mid + 1, end);

    // Merge the two sorted child arrays
    merge(
        tree[2 * index].begin(),
        tree[2 * index].end(),
        tree[2 * index + 1].begin(),
        tree[2 * index + 1].end(),
        back_inserter(tree[index])
    );
}

// Count elements <= x in the inclusive range [left, right]
int query(
    int index,
    int start,
    int end,
    int left,
    int right,
    long long x
)
{
    // No overlap
    if (right < start || end < left)
    {
        return 0;
    }

    // Complete overlap
    if (left <= start && end <= right)
    {
        return upper_bound(
            tree[index].begin(),
            tree[index].end(),
            x
        ) - tree[index].begin();
    }

    int mid = start + (end - start) / 2;

    // Query left child
    int leftResult = query(
        2 * index,
        start,
        mid,
        left,
        right,
        x
    );

    // Query right child
    int rightResult = query(
        2 * index + 1,
        mid + 1,
        end,
        left,
        right,
        x
    );

    return leftResult + rightResult;
}

// Display the original array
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

    // Build the Merge Sort Tree
    build(1, 0, n - 1);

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

    // Process queries
    for (int i = 0; i < q; i++)
    {
        int left, right;
        long long x;

        cout << "\nEnter left, right and target value: ";
        cin >> left >> right >> x;

        if (left < 0 || right >= n || left > right)
        {
            cout << "Invalid range!" << endl;
            continue;
        }

        int answer = query(
            1, 0, n - 1,
            left, right, x
        );

        cout << "Count of elements <= "
             << x << " in range: "
             << answer << endl;
    }

    return 0;
}
