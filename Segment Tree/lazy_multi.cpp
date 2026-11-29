#include <iostream>
using namespace std;

const int MAX_SIZE = 100000;

long long arr[MAX_SIZE];

long long tree[4 * MAX_SIZE];
long long lazyAdd[4 * MAX_SIZE];
long long lazySet[4 * MAX_SIZE];

bool hasSet[4 * MAX_SIZE];

int n;

// Build the segment tree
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

    tree[node] = tree[2 * node] + tree[2 * node + 1];
}

// Apply assignment to a complete segment
void applySet(int node, int left, int right, long long value)
{
    tree[node] = value * (right - left + 1);

    lazySet[node] = value;
    hasSet[node] = true;

    // Assignment replaces previous pending additions
    lazyAdd[node] = 0;
}

// Apply addition to a complete segment
void applyAdd(int node, int left, int right, long long value)
{
    tree[node] += value * (right - left + 1);

    // Keep addition separate from assignment
    lazyAdd[node] += value;
}

// Push pending updates to children
void push(int node, int left, int right)
{
    if (left == right)
    {
        return;
    }

    int mid = left + (right - left) / 2;

    int leftChild = 2 * node;
    int rightChild = 2 * node + 1;

    // First push assignment
    if (hasSet[node])
    {
        applySet(leftChild, left, mid, lazySet[node]);

        applySet(rightChild, mid + 1, right, lazySet[node]);

        hasSet[node] = false;
    }

    // Then push addition
    if (lazyAdd[node] != 0)
    {
        applyAdd(leftChild, left, mid, lazyAdd[node]);

        applyAdd(rightChild, mid + 1, right, lazyAdd[node]);

        lazyAdd[node] = 0;
    }
}

// Add a value to a given range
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
        applyAdd(node, left, right, value);
        return;
    }

    // Partial overlap
    push(node, left, right);

    int mid = left + (right - left) / 2;

    rangeAdd(2 * node, left, mid,
             queryLeft, queryRight, value);

    rangeAdd(2 * node + 1, mid + 1, right,
             queryLeft, queryRight, value);

    // Recalculate parent
    tree[node] = tree[2 * node] + tree[2 * node + 1];
}

// Assign a value to a given range
void rangeAssign(int node, int left, int right,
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
        applySet(node, left, right, value);
        return;
    }

    // Partial overlap
    push(node, left, right);

    int mid = left + (right - left) / 2;

    rangeAssign(2 * node, left, mid,
                queryLeft, queryRight, value);

    rangeAssign(2 * node + 1, mid + 1, right,
                queryLeft, queryRight, value);

    // Recalculate parent
    tree[node] = tree[2 * node] + tree[2 * node + 1];
}

// Find sum of a given range
long long rangeSum(int node, int left, int right,
                   int queryLeft, int queryRight)
{
    // No overlap
    if (right < queryLeft || left > queryRight)
    {
        return 0;
    }

    // Complete overlap
    if (queryLeft <= left && right <= queryRight)
    {
        return tree[node];
    }

    // Partial overlap
    push(node, left, right);

    int mid = left + (right - left) / 2;

    long long leftSum = rangeSum(
        2 * node, left, mid, queryLeft, queryRight
    );

    long long rightSum = rangeSum(
        2 * node + 1, mid + 1, right,
        queryLeft, queryRight
    );

    return leftSum + rightSum;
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

    // Build the segment tree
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
    cout << "2. Range Assignment\n";
    cout << "3. Range Sum Query\n";
    cout << "4. Display Current Array\n";

    for (int i = 0; i < operations; i++)
    {
        int type;

        cout << "\nEnter operation type: ";
        cin >> type;

        int left, right;

        if (type == 1 || type == 2)
        {
            long long value;

            cout << "Enter left and right indices: ";
            cin >> left >> right;

            cout << "Enter value: ";
            cin >> value;

            if (left < 0 || right >= n || left > right)
            {
                cout << "Invalid range. Update skipped." << endl;
                continue;
            }

            if (type == 1)
            {
                rangeAdd(1, 0, n - 1,
                         left, right, value);

                cout << "Range addition completed." << endl;
            }
            else
            {
                rangeAssign(1, 0, n - 1,
                            left, right, value);

                cout << "Range assignment completed." << endl;
            }
        }
        else if (type == 3)
        {
            cout << "Enter left and right indices: ";
            cin >> left >> right;

            if (left < 0 || right >= n || left > right)
            {
                cout << "Invalid range. Query skipped." << endl;
                continue;
            }

            long long result = rangeSum(
                1, 0, n - 1, left, right
            );

            cout << "Range sum: " << result << endl;
        }
        else if (type == 4)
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
