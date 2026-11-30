
#include <iostream>
#include <algorithm>
#include <numeric>
#include <climits>
using namespace std;

const int MAX_SIZE = 100000;

int n;

long long arr[MAX_SIZE];

long long gcdTree[4 * MAX_SIZE];
long long lcmTree[4 * MAX_SIZE];

// Calculate LCM safely without using __int128
long long findLCM(long long a, long long b)
{
    // Propagate an earlier overflow
    if (a == -1 || b == -1)
    {
        return -1;
    }

    long long divisor = gcd(a, b);

    long long reduced = a / divisor;

    // Check for overflow before multiplication
    if (reduced > LLONG_MAX / b)
    {
        return -1;
    }

    return reduced * b;
}

// Build both Segment Trees
void build(int index, int start, int end)
{
    if (start == end)
    {
        gcdTree[index] = arr[start];
        lcmTree[index] = arr[start];
        return;
    }

    int mid = start + (end - start) / 2;

    build(2 * index, start, mid);
    build(2 * index + 1, mid + 1, end);

    // Build GCD tree
    gcdTree[index] = gcd(
        gcdTree[2 * index],
        gcdTree[2 * index + 1]
    );

    // Build LCM tree
    lcmTree[index] = findLCM(
        lcmTree[2 * index],
        lcmTree[2 * index + 1]
    );
}

// Query GCD in range [left, right]
long long queryGCD(
    int index,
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
        return gcdTree[index];
    }

    int mid = start + (end - start) / 2;

    long long leftResult = queryGCD(
        2 * index,
        start,
        mid,
        left,
        right
    );

    long long rightResult = queryGCD(
        2 * index + 1,
        mid + 1,
        end,
        left,
        right
    );

    return gcd(leftResult, rightResult);
}

// Query LCM in range [left, right]
long long queryLCM(
    int index,
    int start,
    int end,
    int left,
    int right
)
{
    // No overlap
    if (right < start || end < left)
    {
        return 1;
    }

    // Complete overlap
    if (left <= start && end <= right)
    {
        return lcmTree[index];
    }

    int mid = start + (end - start) / 2;

    long long leftResult = queryLCM(
        2 * index,
        start,
        mid,
        left,
        right
    );

    long long rightResult = queryLCM(
        2 * index + 1,
        mid + 1,
        end,
        left,
        right
    );

    return findLCM(leftResult, rightResult);
}

// Display original array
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

    cout << "Enter positive array elements:" << endl;

    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];

        if (arr[i] <= 0)
        {
            cout << "Only positive integers are allowed!" << endl;
            return 0;
        }
    }

    // Build both trees
    build(1, 0, n - 1);

    cout << "\n";
    displayArray();

    int q;

    cout << "\nEnter number of queries: ";
    cin >> q;

    if (q < 0)
    {
        cout << "Invalid number of queries!" << endl;
        return 0;
    }

    // Process queries
    for (int i = 0; i < q; i++)
    {
        int left, right;

        cout << "\nEnter left and right indices: ";
        cin >> left >> right;

        if (left < 0 || right >= n || left > right)
        {
            cout << "Invalid range!" << endl;
            continue;
        }

        long long gcdAnswer = queryGCD(
            1, 0, n - 1, left, right
        );

        long long lcmAnswer = queryLCM(
            1, 0, n - 1, left, right
        );

        cout << "Range GCD: "
             << gcdAnswer << endl;

        if (lcmAnswer == -1)
        {
            cout << "Range LCM: Overflow (exceeds LLONG_MAX)"
                 << endl;
        }
        else
        {
            cout << "Range LCM: "
                 << lcmAnswer << endl;
        }
    }

    return 0;
}
