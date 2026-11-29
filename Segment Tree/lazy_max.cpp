#include <iostream>
#include <climits>
using namespace std;

const int MAX_SIZE = 100000;

long long arr[MAX_SIZE];
long long tree[4 * MAX_SIZE];
long long lazy[4 * MAX_SIZE];

int n;

// Build segment tree for maximum
void build(int node, int left, int right)
{
    if (left == right)
    {
        tree[node] = arr[left];
        return;
    }

    int mid = left + (right - left) / 2;

    build(2 * node, left, mid);
    build(2 * node + 1, mid + 1, right);

    tree[node] = max(tree[2 * node], tree[2 * node + 1]);
}

// Push pending updates to children
void push(int node, int left, int right)
{
    if (lazy[node] == 0 || left == right)
    {
        return;
    }

    long long pending = lazy[node];

    // Update left child
    tree[2 * node] += pending;
    lazy[2 * node] += pending;

    // Update right child
    tree[2 * node + 1] += pending;
    lazy[2 * node + 1] += pending;

    // Clear parent's pending update
    lazy[node] = 0;
}

// Add value to a given range
void rangeAdd(int node, int left, int right,
              int queryLeft, int queryRight, long long value)
{
    // No overlap
    if (right < queryLeft || left > queryRight)
    {
        return;
    }

    // Complete overlap
    if (queryLeft <= left && right <= queryRight)
    {
        tree[node] += value;
        lazy[node] += value;
        return;
    }

    // Partial overlap
    push(node, left, right);

    int mid = left + (right - left) / 2;

    rangeAdd(2 * node, left, mid,
             queryLeft, queryRight, value);

    rangeAdd(2 * node + 1, mid + 1, right,
             queryLeft, queryRight, value);

    // Recalculate parent maximum
    tree[node] = max(tree[2 * node], tree[2 * node + 1]);
}

// Find maximum in a given range
long long rangeMax(int node, int left, int right,
                   int queryLeft, int queryRight)
{
    // No overlap
    if (right < queryLeft || left > queryRight)
    {
        return LLONG_MIN;
    }

    // Complete overlap
    if (queryLeft <= left && right <= queryRight)
    {
        return tree[node];
    }

    // Partial overlap
    push(node, left, right);

    int mid = left + (right - left) / 2;

    long long leftMax = rangeMax(
        2 * node, left, mid, queryLeft, queryRight
    );

    long long rightMax = rangeMax(
        2 * node + 1, mid + 1, right,
        queryLeft, queryRight
    );

    return max(leftMax, rightMax);
}

// Display the current array
void collect(int node, int left, int right)
{
    if (left == right)
    {
        arr[left] = tree[node];
        return;
    }

    push(node, left, right);

    int mid = left + (right - left) / 2;

    collect(2 * node, left, mid);
    collect(2 * node + 1, mid + 1, right);
}

int main()
{
    cout << "Enter the number of elements: ";
    cin >> n;

    if (n <= 0 || n > MAX_SIZE)
    {
        cout << "Invalid array size." << endl;
        return 0;
    }

    cout << "Enter array elements: ";

    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    // Build segment tree
    build(1, 0, n - 1);

    int operations;

    cout << "Enter the number of operations: ";
    cin >> operations;

    if (operations < 0)
    {
        cout << "Invalid number of operations." << endl;
        return 0;
    }

    cout << "\nOperation types:\n";
    cout << "1. Range Addition\n";
    cout << "2. Range Maximum Query\n";
    cout << "3. Display Current Array\n";

    for (int i = 0; i < operations; i++)
    {
        int type;

        cout << "\nEnter operation type: ";
        cin >> type;

        int left, right;

        if (type == 1)
        {
            long long value;

            cout << "Enter left and right indices: ";
            cin >> left >> right;

            cout << "Enter value to add: ";
            cin >> value;

            if (left < 0 || right >= n || left > right)
            {
                cout << "Invalid range. Update skipped." << endl;
                continue;
            }

            rangeAdd(1, 0, n - 1,
                     left, right, value);

            cout << "Range addition completed." << endl;
        }
        else if (type == 2)
        {
            cout << "Enter left and right indices: ";
            cin >> left >> right;

            if (left < 0 || right >= n || left > right)
            {
                cout << "Invalid range. Query skipped." << endl;
                continue;
            }

            long long result = rangeMax(
                1, 0, n - 1, left, right
            );

            cout << "Range maximum: " << result << endl;
        }
        else if (type == 3)
        {
            collect(1, 0, n - 1);

            cout << "Current array: ";

            for (int j = 0; j < n; j++)
            {
                cout << arr[j] << " ";
            }

            cout << endl;
        }
        else
        {
            cout << "Invalid operation type." << endl;
        }
    }

    return 0;
}
