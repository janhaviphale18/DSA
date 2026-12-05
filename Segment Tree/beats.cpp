#include <iostream>
#include <algorithm>
#include <climits>
using namespace std;

const int MAX_SIZE = 100000;

long long arr[MAX_SIZE];

struct Node
{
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

    result.max1 = LLONG_MIN;
    result.max2 = LLONG_MIN;
    result.countMax = 0;

    return result;
}

// Merge two child nodes
Node mergeNodes(Node left, Node right)
{
    Node result;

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

// Apply Chmin when it is safe
void applyChmin(int node, long long value)
{
    if (tree[node].max1 <= value)
    {
        return;
    }

    // This function is called only when
    // max2 < value < max1.
    tree[node].max1 = value;
}

// Push the parent's maximum constraint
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

    // Complete overlap and safe Beats condition
    if (left <= start &&
        end <= right &&
        tree[node].max2 < value)
    {
        applyChmin(node, value);
        return;
    }

    // A leaf can always be updated directly
    if (start == end)
    {
        applyChmin(node, value);
        return;
    }

    // Propagate the parent's constraint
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

// Range maximum query
long long rangeMax(int node,
                   int start,
                   int end,
                   int left,
                   int right)
{
    // No overlap
    if (end < left || start > right)
    {
        return LLONG_MIN;
    }

    // Complete overlap
    if (left <= start && end <= right)
    {
        return tree[node].max1;
    }

    // Propagate constraints
    push(node);

    int mid = start + (end - start) / 2;

    long long leftMax = rangeMax(
        node * 2,
        start,
        mid,
        left,
        right
    );

    long long rightMax = rangeMax(
        node * 2 + 1,
        mid + 1,
        end,
        left,
        right
    );

    return max(leftMax, rightMax);
}

// Display the complete array
void displayArray()
{
    cout << "Current array: ";

    for (int i = 0; i < n; i++)
    {
        cout << rangeMax(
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
        cout << "\n2. Range Maximum Query";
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

            cout << "Range maximum: "
                 << rangeMax(
                     1, 0, n - 1,
                     left, right
                 )
                 << endl;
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
