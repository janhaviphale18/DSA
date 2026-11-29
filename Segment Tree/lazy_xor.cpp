#include <iostream>
using namespace std;

const int MAX_SIZE = 100000;

long long arr[MAX_SIZE];

long long tree[4 * MAX_SIZE];
long long lazy[4 * MAX_SIZE];

int n;

// Build XOR segment tree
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

    tree[node] = tree[2 * node] ^ tree[2 * node + 1];
}

// Apply XOR update to a complete segment
void applyXor(int node, int left, int right, long long value)
{
    int length = right - left + 1;

    // XOR changes only when segment length is odd
    if (length % 2 == 1)
    {
        tree[node] ^= value;
    }

    // Combine pending XOR updates
    lazy[node] ^= value;
}

// Push pending updates to children
void push(int node, int left, int right)
{
    if (lazy[node] == 0 || left == right)
    {
        return;
    }

    int mid = left + (right - left) / 2;

    long long pending = lazy[node];

    // Update left child
    applyXor(2 * node, left, mid, pending);

    // Update right child
    applyXor(2 * node + 1, mid + 1, right, pending);

    // Clear parent's pending update
    lazy[node] = 0;
}

// XOR every element in a given range
void rangeXor(int node, int left, int right,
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
        applyXor(node, left, right, value);
        return;
    }

    // Partial overlap
    push(node, left, right);

    int mid = left + (right - left) / 2;

    rangeXor(2 * node, left, mid,
             queryLeft, queryRight, value);

    rangeXor(2 * node + 1, mid + 1, right,
             queryLeft, queryRight, value);

    // Recalculate parent XOR
    tree[node] = tree[2 * node] ^ tree[2 * node + 1];
}

// Find XOR of a given range
long long rangeQuery(int node, int left, int right,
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

    long long leftXor = rangeQuery(
        2 * node, left, mid, queryLeft, queryRight
    );

    long long rightXor = rangeQuery(
        2 * node + 1, mid + 1, right,
        queryLeft, queryRight
    );

    return leftXor ^ rightXor;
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
    cout << "1. Range XOR Update\n";
    cout << "2. Range XOR Query\n";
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

            cout << "Enter XOR value: ";
            cin >> value;

            if (left < 0 || right >= n || left > right)
            {
                cout << "Invalid range. Update skipped." << endl;
                continue;
            }

            if (value < 0)
            {
                cout << "XOR value must be non-negative." << endl;
                continue;
            }

            rangeXor(1, 0, n - 1,
                     left, right, value);

            cout << "Range XOR update completed." << endl;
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

            long long result = rangeQuery(
                1, 0, n - 1, left, right
            );

            cout << "Range XOR: " << result << endl;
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
