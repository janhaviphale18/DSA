#include <iostream>
#include <algorithm>
#include <climits>
using namespace std;

const int MAX_SIZE = 100000;

long long arr[MAX_SIZE];

long long tree[4 * MAX_SIZE];
long long lazy[4 * MAX_SIZE];

int n;

// Build the Segment Tree
void build(int node, int start, int end)
{
    // No pending upper limit
    lazy[node] = LLONG_MAX;

    if (start == end)
    {
        tree[node] = arr[start];
        return;
    }

    int mid = start + (end - start) / 2;

    build(node * 2, start, mid);
    build(node * 2 + 1, mid + 1, end);

    tree[node] = max(
        tree[node * 2],
        tree[node * 2 + 1]
    );
}

// Apply Chmin to a node
void apply(int node, long long value)
{
    tree[node] = min(tree[node], value);

    lazy[node] = min(lazy[node], value);
}

// Push pending Chmin to children
void push(int node)
{
    if (lazy[node] == LLONG_MAX)
    {
        return;
    }

    apply(node * 2, lazy[node]);
    apply(node * 2 + 1, lazy[node]);

    lazy[node] = LLONG_MAX;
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

    // Complete overlap
    if (left <= start && end <= right)
    {
        apply(node, value);
        return;
    }

    // Propagate pending updates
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

    // Recalculate maximum
    tree[node] = max(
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
        return tree[node];
    }

    // Propagate pending updates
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

        cout << "\n1. Range Chmin Update";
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

            long long answer = rangeMax(
                1, 0, n - 1,
                left, right
            );

            cout << "Range maximum: "
                 << answer << endl;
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
