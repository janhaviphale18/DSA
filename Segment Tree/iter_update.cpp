#include <iostream>
using namespace std;

const int MAX_SIZE = 100000;

int n;
long long arr[MAX_SIZE];
long long tree[2 * MAX_SIZE];

// Build the iterative Segment Tree
void build()
{
    // Store elements at leaf positions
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

// Update an element at a given index
void pointUpdate(int index, long long newValue)
{
    // Update the original array
    arr[index] = newValue;

    // Find the corresponding leaf position
    int position = n + index;

    // Update the leaf node
    tree[position] = newValue;

    // Move upwards and update parent nodes
    while (position > 1)
    {
        position /= 2;

        tree[position] =
            tree[2 * position] + tree[2 * position + 1];
    }

    cout << "Element updated successfully!" << endl;
}

// Calculate sum in an inclusive range
long long rangeSum(int left, int right)
{
    left += n;
    right += n;

    long long result = 0;

    while (left <= right)
    {
        if (left % 2 == 1)
        {
            result += tree[left];
            left++;
        }

        if (right % 2 == 0)
        {
            result += tree[right];
            right--;
        }

        left /= 2;
        right /= 2;
    }

    return result;
}

// Display the original array
void displayArray()
{
    cout << "Array: ";

    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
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

    build();

    cout << "\nOriginal ";
    displayArray();

    int index;
    long long newValue;

    cout << "\nEnter index to update: ";
    cin >> index;

    if (index < 0 || index >= n)
    {
        cout << "Invalid index!" << endl;
        return 0;
    }

    cout << "Enter new value: ";
    cin >> newValue;

    pointUpdate(index, newValue);

    cout << "\nUpdated ";
    displayArray();

    int left, right;

    cout << "\nEnter range for sum query: ";
    cin >> left >> right;

    if (left < 0 || right >= n || left > right)
    {
        cout << "Invalid range!" << endl;
        return 0;
    }

    cout << "Updated Range Sum: "
         << rangeSum(left, right) << endl;

    return 0;
}
