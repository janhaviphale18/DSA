#include <iostream>
using namespace std;

const int MAX_SIZE = 100000;

long long tree[2 * MAX_SIZE];

long long arr[MAX_SIZE];

int n;

// Build iterative segment tree
void build()
{
    // Store original elements in leaf positions
    for (int i = 0; i < n; i++)
    {
        tree[n + i] = arr[i];
    }

    // Build internal nodes
    for (int i = n - 1; i > 0; i--)
    {
        tree[i] = tree[2 * i] + tree[2 * i + 1];
    }
}

// Find sum in a given range
long long rangeSum(int left, int right)
{
    // Shift boundaries to leaf positions
    left += n;
    right += n;

    long long result = 0;

    while (left <= right)
    {
        // If left is a right child
        if (left % 2 == 1)
        {
            result += tree[left];
            left++;
        }

        // If right is a left child
        if (right % 2 == 0)
        {
            result += tree[right];
            right--;
        }

        // Move to parent level
        left /= 2;
        right /= 2;
    }

    return result;
}

// Update one array element
void pointUpdate(int index, long long value)
{
    // Move to leaf position
    index += n;

    // Update leaf
    tree[index] = value;

    // Recalculate ancestors
    while (index > 1)
    {
        index /= 2;

        tree[index] = tree[2 * index] + tree[2 * index + 1];
    }

    // Update original array
    arr[index - n] = value;
}

// Display current array
void display()
{
    cout << "Current array: ";

    for (int i = 0; i < n; i++)
    {
        cout << tree[n + i] << " ";
    }

    cout << endl;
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

    // Construct the tree
    build();

    cout << "\nIterative Segment Tree constructed." << endl;

    int operations;

    cout << "Enter the number of operations: ";
    cin >> operations;

    if (operations < 0)
    {
        cout << "Invalid number of operations." << endl;
        return 0;
    }

    cout << "\nOperation types:\n";
    cout << "1. Range Sum Query\n";
    cout << "2. Point Update\n";
    cout << "3. Display Current Array\n";

    for (int i = 0; i < operations; i++)
    {
        int type;

        cout << "\nEnter operation type: ";
        cin >> type;

        if (type == 1)
        {
            int left, right;

            cout << "Enter left and right indices: ";
            cin >> left >> right;

            if (left < 0 || right >= n || left > right)
            {
                cout << "Invalid range." << endl;
                continue;
            }

            long long result = rangeSum(left, right);

            cout << "Range sum: " << result << endl;
        }
        else if (type == 2)
        {
            int index;
            long long value;

            cout << "Enter index to update: ";
            cin >> index;

            cout << "Enter new value: ";
            cin >> value;

            if (index < 0 || index >= n)
            {
                cout << "Invalid index." << endl;
                continue;
            }

            pointUpdate(index, value);

            cout << "Point update completed." << endl;
        }
        else if (type == 3)
        {
            display();
        }
        else
        {
            cout << "Invalid operation type." << endl;
        }
    }

    return 0;
}
