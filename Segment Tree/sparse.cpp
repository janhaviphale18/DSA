#include <iostream>
using namespace std;

const long long MIN_RANGE = 0;
const long long MAX_RANGE = 1000000000000000000LL;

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

long long nodeCount = 0;

// Create a new node
Node* createNode()
{
    nodeCount++;

    return new Node();
}

// Point assignment
void update(Node* &root,
            long long start,
            long long end,
            long long position,
            long long newValue)
{
    // Create node only when required
    if (root == NULL)
    {
        root = createNode();
    }

    // Leaf node: assign the new value
    if (start == end)
    {
        root->sum = newValue;
        return;
    }

    long long mid = start + (end - start) / 2;

    // Update the left subtree
    if (position <= mid)
    {
        update(root->left,
               start,
               mid,
               position,
               newValue);
    }
    // Update the right subtree
    else
    {
        update(root->right,
               mid + 1,
               end,
               position,
               newValue);
    }

    // Recalculate the current interval sum
    long long leftSum = 0;
    long long rightSum = 0;

    if (root->left != NULL)
    {
        leftSum = root->left->sum;
    }

    if (root->right != NULL)
    {
        rightSum = root->right->sum;
    }

    root->sum = leftSum + rightSum;
}

// Range sum query
long long query(Node* root,
                long long start,
                long long end,
                long long queryLeft,
                long long queryRight)
{
    // No node means zero contribution
    if (root == NULL)
    {
        return 0;
    }

    // No overlap
    if (end < queryLeft || start > queryRight)
    {
        return 0;
    }

    // Complete overlap
    if (queryLeft <= start && end <= queryRight)
    {
        return root->sum;
    }

    long long mid = start + (end - start) / 2;

    // Search left and right subtrees
    long long leftSum = query(
        root->left,
        start,
        mid,
        queryLeft,
        queryRight
    );

    long long rightSum = query(
        root->right,
        mid + 1,
        end,
        queryLeft,
        queryRight
    );

    return leftSum + rightSum;
}

// Display total sum
void displayTotal(Node* root)
{
    if (root == NULL)
    {
        cout << "Total sum: 0" << endl;
    }
    else
    {
        cout << "Total sum: " << root->sum << endl;
    }
}

int main()
{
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

        cout << "\n1. Point Assignment";
        cout << "\n2. Range Sum Query";
        cout << "\n3. Display Total Sum";

        cout << "\nEnter operation type: ";
        cin >> type;

        if (type == 1)
        {
            long long position, value;

            cout << "Enter position and new value: ";
            cin >> position >> value;

            if (position < MIN_RANGE ||
                position > MAX_RANGE)
            {
                cout << "Invalid position!" << endl;
                continue;
            }

            update(root,
                   MIN_RANGE,
                   MAX_RANGE,
                   position,
                   value);

            cout << "Position updated successfully." << endl;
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
                root,
                MIN_RANGE,
                MAX_RANGE,
                left,
                right
            );

            cout << "Range sum: " << answer << endl;
        }
        else if (type == 3)
        {
            displayTotal(root);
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
