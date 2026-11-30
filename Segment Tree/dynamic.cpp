#include <iostream>
using namespace std;

struct Node
{
    long long sum;

    Node* left;
    Node* right;

    Node()
    {
        sum = 0;
        left = NULL;
        right = NULL;
    }
};

int nodeCount = 0;

// Create a new node
Node* createNode()
{
    nodeCount++;

    return new Node();
}

// Point update in Dynamic Segment Tree
void update(Node* &root, long long start,
            long long end, long long position,
            long long value)
{
    // Create node only when required
    if (root == NULL)
    {
        root = createNode();
    }

    // Update current node's sum
    root->sum += value;

    // Leaf node reached
    if (start == end)
    {
        return;
    }

    long long mid = start + (end - start) / 2;

    // Move towards the required position
    if (position <= mid)
    {
        update(root->left, start, mid,
               position, value);
    }
    else
    {
        update(root->right, mid + 1, end,
               position, value);
    }
}

// Range sum query
long long query(Node* root, long long start,
                long long end, long long left,
                long long right)
{
    // No node exists in this segment
    if (root == NULL)
    {
        return 0;
    }

    // No overlap
    if (end < left || start > right)
    {
        return 0;
    }

    // Complete overlap
    if (left <= start && end <= right)
    {
        return root->sum;
    }

    long long mid = start + (end - start) / 2;

    // Partial overlap
    long long leftSum = query(
        root->left, start, mid, left, right
    );

    long long rightSum = query(
        root->right, mid + 1, end, left, right
    );

    return leftSum + rightSum;
}

int main()
{
    const long long MIN_RANGE = 0;
    const long long MAX_RANGE = 1000000000LL;

    Node* root = NULL;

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

        cout << "\nEnter operation type (1 = Update, 2 = Query): ";
        cin >> type;

        if (type == 1)
        {
            long long position, value;

            cout << "Enter position and value: ";
            cin >> position >> value;

            if (position < MIN_RANGE ||
                position > MAX_RANGE)
            {
                cout << "Invalid position!" << endl;
                continue;
            }

            update(root, MIN_RANGE, MAX_RANGE,
                   position, value);

            cout << "Point updated successfully." << endl;
        }
        else if (type == 2)
        {
            long long left, right;

            cout << "Enter query range: ";
            cin >> left >> right;

            if (left < MIN_RANGE ||
                right > MAX_RANGE ||
                left > right)
            {
                cout << "Invalid query range!" << endl;
                continue;
            }

            long long answer = query(
                root, MIN_RANGE, MAX_RANGE,
                left, right
            );

            cout << "Range sum: " << answer << endl;
        }
        else
        {
            cout << "Invalid operation type!" << endl;
        }
    }

    cout << "\nTotal nodes created: "
         << nodeCount << endl;

    return 0;
}
