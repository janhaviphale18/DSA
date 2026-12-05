#include <iostream>
#include <algorithm>
#include <climits>
using namespace std;

const int MAX_SIZE = 100000;

long long arr[MAX_SIZE];

struct Node
{
    long long sum;
    long long max1;
    long long max2;

    int countMax;
};

Node tree[4 * MAX_SIZE];

int n;

// Create an empty node
Node emptyNode()
{
    Node result;

    result.sum = 0;
    result.max1 = LLONG_MIN;
    result.max2 = LLONG_MIN;
    result.countMax = 0;

    return result;
}

// Merge information from two children
Node mergeNodes(Node left, Node right)
{
    Node result;

    result.sum = left.sum + right.sum;

    if (left.max1 == right.max1)
    {
        result.max1 = left.max1;

        result.max2 = max(
            left.max2,
            right.max2
        );

        result.countMax =
            left.countMax + right.countMax;
    }
    else if (left.max1 > right.max1)
    {
        result.max1 = left.max1;

        result.max2 = max(
            left.max2,
            right.max1
        );

        result.countMax = left.countMax;
    }
    else
    {
        result.max1 = right.max1;

        result.max2 = max(
            left.max1,
            right.max2
        );

        result.countMax = right.countMax;
    }

    return result;
}

// Build the Segment Tree
void build(int node, int start, int end)
{
    if (start == end)
    {
        tree[node].sum = arr[start];

        tree[node].max1 = arr[start];

        tree[node].max2 = LLONG_MIN;

        tree[node].countMax = 1;

        return;
    }

    int mid = start + (end - start) / 2;

    build(node * 2, start, mid);

    build(node * 2 + 1, mid + 1, end);

    tree[node] = mergeNodes(
        tree[node * 2],
        tree[node * 2 + 1]
    );
}

// Apply Chmin when the Beats condition is satisfied
void applyChmin(int node, long long value)
{
    if (tree[node].max1 <= value)
    {
        return;
    }

    // Reduce the sum of all maximum elements
    tree[node].sum -=
        (tree[node].max1 - value) *
        tree[node].countMax;

    // Update the maximum
    tree[node].max1 = value;
}

// Push the parent's maximum constraint to children
void push(int node)
{
    long long parentMax = tree[node].max1;

    if (tree[node * 2].max1 > parentMax)
    {
        applyChmin(node * 2, parentMax);
    }

    if (tree[node * 2 + 1].max1 > parentMax)
    {
        applyChmin(node * 2 + 1, parentMax);
    }
}

// Range Chmin update
void rangeChmin(int node,
                int start,
                int end,
                int left,
                int right,
                long long value)
{
    // No overlap
    if (end < left || start > right)
    {
        return;
    }

    // Nothing needs to change
    if (tree[node].max1 <= value)
    {
        return;
    }

    // Complete overlap and safe update
    if (left <= start &&
        end <= right &&
        tree[node].max2 < value)
    {
        applyChmin(node, value);
        return;
    }

    // Leaf node
    if (start == end)
    {
        applyChmin(node, value);
        return;
    }

    // Propagate parent constraint
    push(node);

    int mid = start + (end - start) / 2;

    rangeChmin(
        node * 2,
        start,
        mid,
        left,
        right,
        value
    );

    rangeChmin(
        node * 2 + 1,
        mid + 1,
        end,
        left,
        right,
        value
    );

    // Recalculate parent information
    tree[node] = mergeNodes(
        tree[node * 2],
        tree[node * 2 + 1]
    );
}

// Range sum query
long long rangeSum(int node,
                   int start,
                   int end,
                   int left,
                   int right)
{
    // No overlap
    if (end < left || start > right)
    {
        return 0;
    }

    // Complete overlap
    if (left <= start && end <= right)
    {
        return tree[node].sum;
    }

    // Propagate parent constraint
    push(node);

    int mid = start + (end - start) / 2;

    long long leftSum = rangeSum(
        node * 2,
        start,
        mid,
        left,
        right
    );

    long long rightSum = rangeSum(
        node * 2 + 1,
        mid + 1,
        end,
        left,
        right
    );

    return leftSum + rightSum;
}

// Display the current array
void displayArray()
{
    cout << "Current array: ";

    for (int i = 0; i < n; i++)
    {
        cout << rangeSum(
            1, 0, n - 1, i, i
        ) << " ";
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

    cout << "Enter array elements: ";

    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    // Build the Segment Tree
    build(1, 0, n - 1);

    int q;

    cout << "Enter number of operations: ";
    cin >> q;

    if (q < 0)
    {
        cout << "Invalid number of operations!" << endl;
        return 0;
    }

    while (q--)
    {
        int type;

        cout << "\n1. Range Chmin";
        cout << "\n2. Range Sum Query";
        cout << "\n3. Display Array";

        cout << "\nEnter operation type: ";
        cin >> type;

        if (type == 1)
        {
            int left, right;
            long long value;

            cout << "Enter left, right and upper limit: ";
            cin >> left >> right >> value;

            if (left < 0 || right >= n || left > right)
            {
                cout << "Invalid range!" << endl;
                continue;
            }

            rangeChmin(
                1, 0, n - 1,
                left, right, value
            );

            cout << "Range Chmin applied successfully."
                 << endl;
        }
        else if (type == 2)
        {
            int left, right;

            cout << "Enter query range: ";
            cin >> left >> right;

            if (left < 0 || right >= n || left > right)
            {
                cout << "Invalid range!" << endl;
                continue;
            }

            long long answer = rangeSum(
                1, 0, n - 1,
                left, right
            );

            cout << "Range sum: " << answer << endl;
        }
        else if (type == 3)
        {
            displayArray();
        }
        else
        {
            cout << "Invalid operation type!" << endl;
        }
    }

    return 0;
}

