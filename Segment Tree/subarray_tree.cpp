#include <iostream>
#include <algorithm>
#include <climits>
using namespace std;

const int MAX_SIZE = 100000;

// Custom Segment Tree node
struct Node
{
    long long sum;
    long long prefix;
    long long suffix;
    long long best;
};

int n;
long long arr[MAX_SIZE];
Node tree[4 * MAX_SIZE];

// Create a node representing one array element
Node makeNode(long long value)
{
    Node result;

    result.sum = value;
    result.prefix = value;
    result.suffix = value;
    result.best = value;

    return result;
}

// Merge two adjacent Segment Tree nodes
Node mergeNodes(Node left, Node right)
{
    Node result;

    result.sum = left.sum + right.sum;

    result.prefix = max(
        left.prefix,
        left.sum + right.prefix
    );

    result.suffix = max(
        right.suffix,
        right.sum + left.suffix
    );

    result.best = max(
        max(left.best, right.best),
        left.suffix + right.prefix
    );

    return result;
}

// Build the Segment Tree
void build(int index, int start, int end)
{
    if (start == end)
    {
        tree[index] = makeNode(arr[start]);
        return;
    }

    int mid = start + (end - start) / 2;

    build(2 * index, start, mid);
    build(2 * index + 1, mid + 1, end);

    tree[index] = mergeNodes(
        tree[2 * index],
        tree[2 * index + 1]
    );
}

// Query the maximum subarray sum in [left, right]
Node query(
    int index,
    int start,
    int end,
    int left,
    int right
)
{
    // Complete overlap
    if (left <= start && end <= right)
    {
        return tree[index];
    }

    int mid = start + (end - start) / 2;

    // Query lies completely in the left child
    if (right <= mid)
    {
        return query(
            2 * index,
            start,
            mid,
            left,
            right
        );
    }

    // Query lies completely in the right child
    if (left > mid)
    {
        return query(
            2 * index + 1,
            mid + 1,
            end,
            left,
            right
        );
    }

    // Query overlaps both children
    Node leftResult = query(
        2 * index,
        start,
        mid,
        left,
        right
    );

    Node rightResult = query(
        2 * index + 1,
        mid + 1,
        end,
        left,
        right
    );

    return mergeNodes(leftResult, rightResult);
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

        Node answer = query(
            1, 0, n - 1, left, right
        );

        cout << "Maximum Subarray Sum: "
             << answer.best << endl;
    }

    return 0;
}
