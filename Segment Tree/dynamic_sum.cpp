#include <iostream>
using namespace std;

const long long MIN_RANGE = 0;
const long long MAX_RANGE = 1000000000LL;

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

// Create a new node dynamically
Node* createNode()
{
    nodeCount++;

    return new Node();
}

// Add a value at a particular position
void update(Node* &root,
            long long start,
            long long end,
            long long position,
            long long value)
{
    // Create node if it does not exist
    if (root == NULL)
    {
        root = createNode();
    }

    // Update sum of the current interval
    root->sum += value;

    // Stop at the required position
    if (start == end)
    {
        return;
    }

    long long mid = start + (end - start) / 2;

    // Search in the left half
    if (position <= mid)
    {
        update(root->left,
               start,
               mid,
               position,
               value);
    }
    // Search in the right half
    else
    {
        update(root->right,
               mid + 1,
               end,
               position,
               value);
    }
}

// Calculate sum over a given range
long long rangeSum(Node* root,
                   long long start,
                   long long end,
                   long long queryLeft,
                   long long queryRight)
{
    // Missing node contributes zero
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

    // Query left and right children
    long long leftSum = rangeSum(
        root->left,
        start,
        mid,
        queryLeft,
        queryRight
    );

    long long rightSum = rangeSum(
        root->right,
        mid + 1,
        end,
        queryLeft,
        queryRight
    );

    return leftSum + rightSum;
}

// Display the sum of the entire coordinate range
void displayTotalSum(Node* root)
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

        cout << "\n1. Point Update";
        cout << "\n2. Range Sum Query";
        cout << "\n3. Display Total Sum";

        cout << "\nEnter operation type: ";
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

            update(root,
                   MIN_RANGE,
                   MAX_RANGE,
                   position,
                   value);

            cout << "Update completed successfully." << endl;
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

            long long answer = rangeSum(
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
            displayTotalSum(root);
        }
        else
        {
            cout << "Invalid operation type!" << endl;
        }
    }

    cout << "\nTotal nodes created: " << nodeCount << endl;

    return 0;
}
