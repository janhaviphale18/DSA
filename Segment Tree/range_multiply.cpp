#include <iostream>
using namespace std;

const int MAX_SIZE = 100000;
const long long MOD = 1000000007LL;

long long arr[MAX_SIZE];
long long tree[4 * MAX_SIZE];
long long lazy[4 * MAX_SIZE];

int n;

// Normalize values into the range [0, MOD - 1]
long long normalize(long long value)
{
    value %= MOD;

    if (value < 0)
    {
        value += MOD;
    }

    return value;
}

// Build the Segment Tree
void build(int node, int start, int end)
{
    // Initialize lazy multiplier
    lazy[node] = 1;

    if (start == end)
    {
        tree[node] = normalize(arr[start]);
        return;
    }

    int mid = start + (end - start) / 2;

    build(node * 2, start, mid);
    build(node * 2 + 1, mid + 1, end);

    tree[node] =
        (tree[node * 2] + tree[node * 2 + 1]) % MOD;
}

// Apply multiplication directly to a node
void apply(int node, int start, int end,
           long long value)
{
    tree[node] = (tree[node] * value) % MOD;

    lazy[node] = (lazy[node] * value) % MOD;
}

// Push pending multiplication to children
void push(int node, int start, int end)
{
    if (lazy[node] == 1 || start == end)
    {
        return;
    }

    int mid = start + (end - start) / 2;

    apply(node * 2, start, mid, lazy[node]);

    apply(node * 2 + 1, mid + 1, end, lazy[node]);

    // Reset the parent's pending multiplier
    lazy[node] = 1;
}

// Range multiplication
void rangeMultiply(int node,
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
        apply(node, start, end, value);
        return;
    }

    // Resolve pending updates
    push(node, start, end);

    int mid = start + (end - start) / 2;

    rangeMultiply(
        node * 2,
        start,
        mid,
        left,
        right,
        value
    );

    rangeMultiply(
        node * 2 + 1,
        mid + 1,
        end,
        left,
        right,
        value
    );

    // Recalculate parent sum
    tree[node] =
        (tree[node * 2] + tree[node * 2 + 1]) % MOD;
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
        return tree[node];
    }

    // Resolve pending updates
    push(node, start, end);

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

    return (leftSum + rightSum) % MOD;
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

        cout << "\n1. Range Multiplication";
        cout << "\n2. Range Sum Query";
        cout << "\nEnter operation type: ";

        cin >> type;

        if (type == 1)
        {
            int left, right;
            long long value;

            cout << "Enter left, right and multiplier: ";
            cin >> left >> right >> value;

            if (left < 0 || right >= n || left > right)
            {
                cout << "Invalid range!" << endl;
                continue;
            }

            value = normalize(value);

            rangeMultiply(
                1, 0, n - 1,
                left, right, value
            );

            cout << "Range multiplied successfully." << endl;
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
        else
        {
            cout << "Invalid operation type!" << endl;
        }
    }

    return 0;
}
