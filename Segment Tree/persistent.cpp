#include <iostream>
using namespace std;

const int MAX_SIZE = 100000;
const int MAX_OPERATIONS = 100000;
const int MAX_NODES = 4000005;

struct Node
{
    int left;
    int right;
    long long sum;
};

int n, q;

long long arr[MAX_SIZE];

// Node pool
Node tree[MAX_NODES];

int nodeCount = 0;

// Root of every version
int root[MAX_OPERATIONS + 1];

// Create a new node in the node pool
int createNode()
{
    if (nodeCount + 1 >= MAX_NODES)
    {
        return 0;
    }

    nodeCount++;

    tree[nodeCount].left = 0;
    tree[nodeCount].right = 0;
    tree[nodeCount].sum = 0;

    return nodeCount;
}

// Build the initial Segment Tree
int build(int start, int end)
{
    int current = createNode();

    if (current == 0)
    {
        return 0;
    }

    // Leaf node
    if (start == end)
    {
        tree[current].sum = arr[start];
        return current;
    }

    int mid = start + (end - start) / 2;

    tree[current].left = build(start, mid);
    tree[current].right = build(mid + 1, end);

    if (tree[current].left == 0 ||
        tree[current].right == 0)
    {
        return 0;
    }

    tree[current].sum =
        tree[tree[current].left].sum +
        tree[tree[current].right].sum;

    return current;
}

// Create a new version using path copying
int update(
    int previousRoot,
    int start,
    int end,
    int position,
    long long newValue
)
{
    // Create a copy of the previous node
    int current = createNode();

    if (current == 0)
    {
        return 0;
    }

    tree[current] = tree[previousRoot];

    // Leaf node
    if (start == end)
    {
        tree[current].sum = newValue;
        return current;
    }

    int mid = start + (end - start) / 2;

    if (position <= mid)
    {
        // Create new nodes only in the left subtree
        int newLeft = update(
            tree[previousRoot].left,
            start,
            mid,
            position,
            newValue
        );

        if (newLeft == 0)
        {
            return 0;
        }

        tree[current].left = newLeft;
    }
    else
    {
        // Create new nodes only in the right subtree
        int newRight = update(
            tree[previousRoot].right,
            mid + 1,
            end,
            position,
            newValue
        );

        if (newRight == 0)
        {
            return 0;
        }

        tree[current].right = newRight;
    }

    // Recalculate the current node
    tree[current].sum =
        tree[tree[current].left].sum +
        tree[tree[current].right].sum;

    return current;
}

// Query the sum in a particular version
long long rangeSum(
    int current,
    int start,
    int end,
    int left,
    int right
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
        return tree[current].sum;
    }

    int mid = start + (end - start) / 2;

    long long leftResult = rangeSum(
        tree[current].left,
        start,
        mid,
        left,
        right
    );

    long long rightResult = rangeSum(
        tree[current].right,
        mid + 1,
        end,
        left,
        right
    );

    return leftResult + rightResult;
}

// Display an array represented by a particular version
void displayVersion(int version)
{
    cout << "Version " << version << ": ";

    for (int i = 0; i < n; i++)
    {
        cout << rangeSum(
            root[version],
            0,
            n - 1,
            i,
            i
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

    cout << "Enter array elements:" << endl;

    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    // Build Version 0
    root[0] = build(0, n - 1);

    if (root[0] == 0)
    {
        cout << "Unable to build initial tree!" << endl;
        return 0;
    }

    cout << "\nInitial version created successfully." << endl;

    displayVersion(0);

    cout << "\nEnter number of operations: ";
    cin >> q;

    if (q < 0 || q > MAX_OPERATIONS)
    {
        cout << "Invalid number of operations!" << endl;
        return 0;
    }

    int versionCount = 0;

    for (int i = 0; i < q; i++)
    {
        int type;

        cout << "\nEnter operation type:" << endl;
        cout << "1 = Create new version using point update" << endl;
        cout << "2 = Range sum query on a version" << endl;

        cin >> type;

        if (type == 1)
        {
            int baseVersion;
            int position;
            long long newValue;

            cout << "Enter base version: ";
            cin >> baseVersion;

            cout << "Enter index to update: ";
            cin >> position;

            cout << "Enter new value: ";
            cin >> newValue;

            if (baseVersion < 0 ||
                baseVersion > versionCount)
            {
                cout << "Invalid version!" << endl;
                continue;
            }

            if (position < 0 || position >= n)
            {
                cout << "Invalid index!" << endl;
                continue;
            }

            int newRoot = update(
                root[baseVersion],
                0,
                n - 1,
                position,
                newValue
            );

            if (newRoot == 0)
            {
                cout << "Node pool capacity exceeded!" << endl;
                return 0;
            }

            versionCount++;

            root[versionCount] = newRoot;

            cout << "New version created: "
                 << versionCount << endl;

            displayVersion(versionCount);
        }
        else if (type == 2)
        {
            int version;
            int left, right;

            cout << "Enter version number: ";
            cin >> version;

            cout << "Enter left and right indices: ";
            cin >> left >> right;

            if (version < 0 || version > versionCount)
            {
                cout << "Invalid version!" << endl;
                continue;
            }

            if (left < 0 || right >= n || left > right)
            {
                cout << "Invalid range!" << endl;
                continue;
            }

            long long answer = rangeSum(
                root[version],
                0,
                n - 1,
                left,
                right
            );

            cout << "Range Sum in Version "
                 << version << ": "
                 << answer << endl;
        }
        else
        {
            cout << "Invalid operation type!" << endl;
        }
    }

    cout << "\nTotal versions created: "
         << versionCount + 1 << endl;

    cout << "Total nodes allocated: "
         << nodeCount << endl;

    return 0;
}
