#include <iostream>
#include <algorithm>
using namespace std;

const int MAX_SIZE = 100000;

struct Operation
{
    int type;
    long long x;
    long long y;
};

int n, q;
int compressedSize;

long long arr[MAX_SIZE];
long long coordinates[MAX_SIZE];

long long frequency[MAX_SIZE];
long long tree[2 * MAX_SIZE];

Operation operations[MAX_SIZE];

// Find the compressed index of an exact value
int getIndex(long long value)
{
    return lower_bound(
        coordinates,
        coordinates + compressedSize,
        value
    ) - coordinates;
}

// Build the iterative frequency Segment Tree
void build()
{
    // Store frequencies at leaf positions
    for (int i = 0; i < compressedSize; i++)
    {
        tree[compressedSize + i] = frequency[i];
    }

    // Build internal nodes
    for (int i = compressedSize - 1; i > 0; i--)
    {
        tree[i] = tree[2 * i] + tree[2 * i + 1];
    }
}

// Add or remove one occurrence at a compressed index
void pointUpdate(int index, int change)
{
    int position = compressedSize + index;

    tree[position] += change;

    // Recalculate all affected ancestors
    while (position > 1)
    {
        position /= 2;

        tree[position] =
            tree[2 * position] + tree[2 * position + 1];
    }
}

// Find the sum of frequencies in [left, right]
long long rangeSum(int left, int right)
{
    left += compressedSize;
    right += compressedSize;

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

// Count values in the original value range [low, high]
long long countInRange(long long low, long long high)
{
    if (low > high)
    {
        return 0;
    }

    // First compressed value >= low
    int left = lower_bound(
        coordinates,
        coordinates + compressedSize,
        low
    ) - coordinates;

    // First compressed value > high
    int right = upper_bound(
        coordinates,
        coordinates + compressedSize,
        high
    ) - coordinates - 1;

    // No compressed values belong to this range
    if (left >= compressedSize || right < 0 || left > right)
    {
        return 0;
    }

    return rangeSum(left, right);
}

// Display the current elements in sorted order
void displayFrequencies()
{
    cout << "\nCurrent frequencies:\n";

    bool found = false;

    for (int i = 0; i < compressedSize; i++)
    {
        if (frequency[i] > 0)
        {
            cout << coordinates[i]
                 << " : " << frequency[i] << endl;

            found = true;
        }
    }

    if (!found)
    {
        cout << "No elements present." << endl;
    }
}

int main()
{
    cout << "Enter number of initial elements: ";
    cin >> n;

    if (n <= 0 || n > MAX_SIZE)
    {
        cout << "Invalid array size!" << endl;
        return 0;
    }

    cout << "Enter array elements:" << endl;

    int totalValues = 0;

    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];

        // Collect initial values for compression
        coordinates[totalValues++] = arr[i];
    }

    cout << "Enter number of operations: ";
    cin >> q;

    if (q < 0 || q > MAX_SIZE || n + q > MAX_SIZE)
    {
        cout << "Invalid number of operations!" << endl;
        return 0;
    }

    cout << "\nEnter operations:" << endl;
    cout << "1 x     -> Insert x" << endl;
    cout << "2 x     -> Delete one occurrence of x" << endl;
    cout << "3 L R   -> Count values in range [L, R]" << endl;

    // Read and store all operations
    for (int i = 0; i < q; i++)
    {
        cin >> operations[i].type;

        if (operations[i].type == 1 ||
            operations[i].type == 2)
        {
            cin >> operations[i].x;

            // Collect future update values
            coordinates[totalValues++] = operations[i].x;
        }
        else if (operations[i].type == 3)
        {
            cin >> operations[i].x >> operations[i].y;
        }
        else
        {
            cout << "Invalid operation type!" << endl;
            return 0;
        }
    }

    // Sort all collected values
    sort(
        coordinates,
        coordinates + totalValues
    );

    // Remove duplicate values
    compressedSize = unique(
        coordinates,
        coordinates + totalValues
    ) - coordinates;

    // Initialize frequencies
    for (int i = 0; i < n; i++)
    {
        int index = getIndex(arr[i]);
        frequency[index]++;
    }

    // Build the frequency Segment Tree
    build();

    cout << "\nCoordinate compression completed." << endl;
    cout << "Number of distinct values: "
         << compressedSize << endl;

    cout << "\nProcessing operations:" << endl;

    // Process operations in their original order
    for (int i = 0; i < q; i++)
    {
        int type = operations[i].type;

        if (type == 1)
        {
            long long value = operations[i].x;

            int index = getIndex(value);

            frequency[index]++;
            pointUpdate(index, 1);

            cout << "Inserted " << value << endl;
        }
        else if (type == 2)
        {
            long long value = operations[i].x;

            int index = getIndex(value);

            if (frequency[index] == 0)
            {
                cout << "Cannot delete " << value
                     << ": value not present." << endl;
            }
            else
            {
                frequency[index]--;
                pointUpdate(index, -1);

                cout << "Deleted one occurrence of "
                     << value << endl;
            }
        }
        else if (type == 3)
        {
            long long low = operations[i].x;
            long long high = operations[i].y;

            if (low > high)
            {
                cout << "Invalid value range!" << endl;
                continue;
            }

            long long answer = countInRange(low, high);

            cout << "Count in range ["
                 << low << ", " << high << "]: "
                 << answer << endl;
        }
    }

    displayFrequencies();

    return 0;
}
