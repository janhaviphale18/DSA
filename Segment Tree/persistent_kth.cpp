#include <iostream>
#include <algorithm>
using namespace std;

const int MAX_SIZE = 100000;
const int MAX_NODES = 2500005;

struct Node
{
    int left;
    int right;
    int sum;
};

Node tree[MAX_NODES];

int root[MAX_SIZE + 1];

int nodeCount = 0;

// Create a new node by copying an existing node
int createNode(int previous)
{
    nodeCount++;

    tree[nodeCount] = tree[previous];

    return nodeCount;
}

// Insert one occurrence into a persistent segment tree
int update(int previousRoot, int start, int end, int position)
{
    int currentRoot = createNode(previousRoot);

    tree[currentRoot].sum++;

    if (start == end)
    {
        return currentRoot;
    }

    int mid = start + (end - start) / 2;

    if (position <= mid)
    {
        tree[currentRoot].left =
            update(tree[previousRoot].left,
                   start, mid, position);
    }
    else
    {
        tree[currentRoot].right =
            update(tree[previousRoot].right,
                   mid + 1, end, position);
    }

    return currentRoot;
}

// Find the Kth smallest element using two versions
int kthSmallest(int leftRoot, int rightRoot,
                int start, int end, int k)
{
    if (start == end)
    {
        return start;
    }

    int mid = start + (end - start) / 2;

    int leftCount =
        tree[tree[rightRoot].left].sum -
        tree[tree[leftRoot].left].sum;

    if (k <= leftCount)
    {
        return kthSmallest(
            tree[leftRoot].left,
            tree[rightRoot].left,
            start, mid, k
        );
    }
    else
    {
        return kthSmallest(
            tree[leftRoot].right,
            tree[rightRoot].right,
            mid + 1, end, k - leftCount
        );
    }
}

int main()
{
    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    if (n <= 0 || n > MAX_SIZE)
    {
        cout << "Invalid array size!" << endl;
        return 0;
    }

    int arr[MAX_SIZE];
    int sorted[MAX_SIZE];

    cout << "Enter array elements: ";

    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
        sorted[i] = arr[i];
    }

    // Coordinate compression
    sort(sorted, sorted + n);

    int m = unique(sorted, sorted + n) - sorted;

    // Build persistent prefix frequency trees
    root[0] = 0;

    for (int i = 0; i < n; i++)
    {
        int compressedIndex =
            lower_bound(sorted, sorted + m, arr[i]) - sorted;

        root[i + 1] = update(
            root[i], 0, m - 1, compressedIndex
        );
    }

    int q;

    cout << "Enter number of queries: ";
    cin >> q;

    if (q < 0)
    {
        cout << "Invalid number of queries!" << endl;
        return 0;
    }

    while (q--)
    {
        int l, r, k;

        cout << "\nEnter L, R and K: ";
        cin >> l >> r >> k;

        // Validate query
        if (l < 0 || r >= n || l > r)
        {
            cout << "Invalid range!" << endl;
            continue;
        }

        if (k < 1 || k > r - l + 1)
        {
            cout << "Invalid K value!" << endl;
            continue;
        }

        // Find compressed index of Kth smallest
        int answerIndex = kthSmallest(
            root[l],
            root[r + 1],
            0,
            m - 1,
            k
        );

        // Convert compressed index to original value
        cout << "Kth smallest element: "
             << sorted[answerIndex] << endl;
    }

    return 0;
}
