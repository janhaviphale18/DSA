#include <iostream>
#include <algorithm>
using namespace std;

const int MAX_SIZE = 100005;

struct Element
{
    int value;
    int index;
};

struct Query
{
    int left;
    int right;
    int k;
    int id;
};

int arr[MAX_SIZE];

Element elements[MAX_SIZE];

Query queries[MAX_SIZE];

long long answers[MAX_SIZE];

int tree[4 * MAX_SIZE];

int n, q;

// Sort elements by descending value
bool compareElements(Element a, Element b)
{
    if (a.value == b.value)
    {
        return a.index < b.index;
    }

    return a.value > b.value;
}

// Sort queries by descending threshold
bool compareQueries(Query a, Query b)
{
    if (a.k == b.k)
    {
        return a.id < b.id;
    }

    return a.k > b.k;
}

// Build Segment Tree with all zeros
void build(int node, int start, int end)
{
    tree[node] = 0;

    if (start == end)
    {
        return;
    }

    int mid = start + (end - start) / 2;

    build(node * 2, start, mid);

    build(node * 2 + 1, mid + 1, end);
}

// Point update: activate an index
void pointUpdate(int node,
                 int start,
                 int end,
                 int index)
{
    if (start == end)
    {
        tree[node] = 1;
        return;
    }

    int mid = start + (end - start) / 2;

    if (index <= mid)
    {
        pointUpdate(
            node * 2,
            start,
            mid,
            index
        );
    }
    else
    {
        pointUpdate(
            node * 2 + 1,
            mid + 1,
            end,
            index
        );
    }

    tree[node] =
        tree[node * 2] +
        tree[node * 2 + 1];
}

// Range sum query
int rangeSum(int node,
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
        return tree[node];
    }

    int mid = start + (end - start) / 2;

    int leftSum = rangeSum(
        node * 2,
        start,
        mid,
        left,
        right
    );

    int rightSum = rangeSum(
        node * 2 + 1,
        mid + 1,
        end,
        left,
        right
    );

    return leftSum + rightSum;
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

    cout << "Enter array elements: ";

    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];

        elements[i].value = arr[i];
        elements[i].index = i;
    }

    cout << "Enter number of queries: ";
    cin >> q;

    if (q < 0 || q > MAX_SIZE)
    {
        cout << "Invalid number of queries!" << endl;
        return 0;
    }

    for (int i = 0; i < q; i++)
    {
        cout << "\nQuery " << i + 1
             << " (L R K): ";

        cin >> queries[i].left
            >> queries[i].right
            >> queries[i].k;

        if (queries[i].left < 0 ||
            queries[i].right >= n ||
            queries[i].left > queries[i].right)
        {
            cout << "Invalid query range!" << endl;
            return 0;
        }

        queries[i].id = i;
    }

    // Sort elements by descending value
    sort(
        elements,
        elements + n,
        compareElements
    );

    // Sort queries by descending threshold
    sort(
        queries,
        queries + q,
        compareQueries
    );

    // Initialize Segment Tree
    build(1, 0, n - 1);

    int pointer = 0;

    // Process queries offline
    for (int i = 0; i < q; i++)
    {
        int k = queries[i].k;

        // Activate all elements strictly greater than k
        while (pointer < n &&
               elements[pointer].value > k)
        {
            pointUpdate(
                1,
                0,
                n - 1,
                elements[pointer].index
            );

            pointer++;
        }

        // Answer the current query
        int answer = rangeSum(
            1,
            0,
            n - 1,
            queries[i].left,
            queries[i].right
        );

        // Store answer in original query position
        answers[queries[i].id] = answer;
    }

    cout << "\nAnswers in Original Query Order:\n";

    for (int i = 0; i < q; i++)
    {
        cout << "Query " << i + 1
             << ": " << answers[i] << endl;
    }

    return 0;
}
