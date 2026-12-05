#include <iostream>
#include <algorithm>
#include <climits>
using namespace std;

const int MAX_SIZE = 100005;

long long arr[MAX_SIZE];

struct Node
{
    long long sum;
    long long minimum;
    long long maximum;
};

Node tree[4 * MAX_SIZE];

long long lazy[4 * MAX_SIZE];

int n;

// Merge two child nodes
Node mergeNodes(Node left, Node right)
{
    Node result;

    result.sum = left.sum + right.sum;

    result.minimum = min(
        left.minimum,
        right.minimum
    );

    result.maximum = max(
        left.maximum,
        right.maximum
    );

    return result;
}

// Build Segment Tree
void build(int node, int start, int end)
{
    lazy[node] = 0;

    if (start == end)
    {
        tree[node].sum = arr[start];

        tree[node].minimum = arr[start];

        tree[node].maximum = arr[start];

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

// Apply addition directly to a node
void applyUpdate(int node,
                 int start,
                 int end,
                 long long value)
{
    int length = end - start + 1;

    tree[node].sum += value * length;

    tree[node].minimum += value;

    tree[node].maximum += value;

    lazy[node] += value;
}

// Push pending lazy update to children
void push(int node, int start, int end)
{
    if (lazy[node] == 0 || start == end)
    {
        return;
    }

    int mid = start + (end - start) / 2;

    applyUpdate(
        node * 2,
        start,
        mid,
        lazy[node]
    );

    applyUpdate(
        node * 2 + 1,
        mid + 1,
        end,
        lazy[node]
    );

    lazy[node] = 0;
}

// Range addition
void rangeAdd(int node,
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
        applyUpdate(
            node,
            start,
            end,
            value
        );

        return;
    }

    // Propagate pending updates
    push(node, start, end);

    int mid = start + (end - start) / 2;

    rangeAdd(
        node * 2,
        start,
        mid,
        left,
        right,
        value
    );

    rangeAdd(
        node * 2 + 1,
        mid + 1,
        end,
        left,
        right,
        value
    );

    // Merge updated children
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
    if (end < left || start > right)
    {
        return 0;
    }

    if (left <= start && end <= right)
    {
        return tree[node].sum;
    }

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

    return leftSum + rightSum;
}

// Range minimum query
long long rangeMin(int node,
                   int start,
                   int end,
                   int left,
                   int right)
{
    if (end < left || start > right)
    {
        return LLONG_MAX;
    }

    if (left <= start && end <= right)
    {
        return tree[node].minimum;
    }

    push(node, start, end);

    int mid = start + (end - start) / 2;

    long long leftMin = rangeMin(
        node * 2,
        start,
        mid,
        left,
        right
    );

    long long rightMin = rangeMin(
        node * 2 + 1,
        mid + 1,
        end,
        left,
        right
    );

    return min(leftMin, rightMin);
}

// Range maximum query
long long rangeMax(int node,
                   int start,
                   int end,
                   int left,
                   int right)
{
    if (end < left || start > right)
    {
        return LLONG_MIN;
    }

    if (left <= start && end <= right)
    {
        return tree[node].maximum;
    }

    push(node, start, end);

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

// Point assignment
void pointUpdate(int node,
                 int start,
                 int end,
                 int index,
                 long long newValue)
{
    if (start == end)
    {
        tree[node].sum = newValue;

        tree[node].minimum = newValue;

        tree[node].maximum = newValue;

        lazy[node] = 0;

        return;
    }

    push(node, start, end);

    int mid = start + (end - start) / 2;

    if (index <= mid)
    {
        pointUpdate(
            node * 2,
            start,
            mid,
            index,
            newValue
        );
    }
    else
    {
        pointUpdate(
            node * 2 + 1,
            mid + 1,
            end,
            index,
            newValue
        );
    }

    tree[node] = mergeNodes(
        tree[node * 2],
        tree[node * 2 + 1]
    );
}

// Display current array
void displayArray()
{
    cout << "\nCurrent Array: ";

    for (int i = 0; i < n; i++)
    {
        cout << rangeSum(
            1, 0, n - 1,
            i, i
        ) << " ";
    }

    cout << endl;
}

// Main application
int main()
{
    cout << "ADVANCED SEGMENT TREE APPLICATION\n";

    cout << "\nEnter number of elements: ";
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

    // Build Segment Tree
    build(1, 0, n - 1);

    cout << "\nSegment Tree constructed successfully!\n";

    int choice;

    do
    {
        cout << "\n========== MENU ==========\n";

        cout << "1. Range Addition\n";
        cout << "2. Range Sum Query\n";
        cout << "3. Range Minimum Query\n";
        cout << "4. Range Maximum Query\n";
        cout << "5. Point Assignment\n";
        cout << "6. Display Array\n";
        cout << "7. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1)
        {
            int left, right;
            long long value;

            cout << "Enter L, R and addition value: ";

            cin >> left >> right >> value;

            if (left < 0 ||
                right >= n ||
                left > right)
            {
                cout << "Invalid range!" << endl;
                continue;
            }

            rangeAdd(
                1, 0, n - 1,
                left, right, value
            );

            cout << "Range addition completed.\n";
        }
        else if (choice == 2)
        {
            int left, right;

            cout << "Enter L and R: ";
            cin >> left >> right;

            if (left < 0 ||
                right >= n ||
                left > right)
            {
                cout << "Invalid range!" << endl;
                continue;
            }

            cout << "Range Sum = "
                 << rangeSum(
                    1, 0, n - 1,
                    left, right
                 )
                 << endl;
        }
        else if (choice == 3)
        {
            int left, right;

            cout << "Enter L and R: ";
            cin >> left >> right;

            if (left < 0 ||
                right >= n ||
                left > right)
            {
                cout << "Invalid range!" << endl;
                continue;
            }

            cout << "Range Minimum = "
                 << rangeMin(
                    1, 0, n - 1,
                    left, right
                 )
                 << endl;
        }
        else if (choice == 4)
        {
            int left, right;

            cout << "Enter L and R: ";
            cin >> left >> right;

            if (left < 0 ||
                right >= n ||
                left > right)
            {
                cout << "Invalid range!" << endl;
                continue;
            }

            cout << "Range Maximum = "
                 << rangeMax(
                    1, 0, n - 1,
                    left, right
                 )
                 << endl;
        }
        else if (choice == 5)
        {
            int index;
            long long newValue;

            cout << "Enter index and new value: ";

            cin >> index >> newValue;

            if (index < 0 || index >= n)
            {
                cout << "Invalid index!" << endl;
                continue;
            }

            pointUpdate(
                1, 0, n - 1,
                index, newValue
            );

            cout << "Point assignment completed.\n";
        }
        else if (choice == 6)
        {
            displayArray();
        }
        else if (choice == 7)
        {
            cout << "Exiting application.\n";
        }
        else
        {
            cout << "Invalid choice!\n";
        }

    } while (choice != 7);

    return 0;
}
