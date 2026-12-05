#include <iostream>
using namespace std;

const int MAX_SIZE = 100005;
const int MAX_EDGES = 2 * MAX_SIZE;

int n;

// Original tree values
long long value[MAX_SIZE];

// Adjacency list using arrays
int head[MAX_SIZE];
int to[MAX_EDGES];
int nextEdge[MAX_EDGES];

int edgeCount = 0;

// Euler Tour arrays
int tin[MAX_SIZE];
int tout[MAX_SIZE];

long long flat[MAX_SIZE];

int timer = 0;

// Segment Tree
long long tree[4 * MAX_SIZE];

// Initialize adjacency list
void initializeGraph()
{
    for (int i = 1; i <= n; i++)
    {
        head[i] = -1;
    }

    edgeCount = 0;
}

// Add a directed edge
void addDirectedEdge(int u, int v)
{
    to[edgeCount] = v;

    nextEdge[edgeCount] = head[u];

    head[u] = edgeCount;

    edgeCount++;
}

// Add an undirected edge
void addEdge(int u, int v)
{
    addDirectedEdge(u, v);
    addDirectedEdge(v, u);
}

// DFS for Euler Tour
void dfs(int node, int parent)
{
    tin[node] = timer;

    flat[timer] = value[node];

    timer++;

    for (int edge = head[node];
         edge != -1;
         edge = nextEdge[edge])
    {
        int child = to[edge];

        if (child != parent)
        {
            dfs(child, node);
        }
    }

    tout[node] = timer - 1;
}

// Build Segment Tree
void build(int node, int start, int end)
{
    if (start == end)
    {
        tree[node] = flat[start];
        return;
    }

    int mid = start + (end - start) / 2;

    build(node * 2, start, mid);

    build(node * 2 + 1, mid + 1, end);

    tree[node] =
        tree[node * 2] +
        tree[node * 2 + 1];
}

// Point update
void pointUpdate(int node,
                 int start,
                 int end,
                 int index,
                 long long newValue)
{
    if (start == end)
    {
        tree[node] = newValue;
        return;
    }

    int mid = start + (end - start) / 2;

    if (index <= mid)
    {
        pointUpdate(
            node * 2,
            start,
            mid,
            index,
            newValue
        );
    }
    else
    {
        pointUpdate(
            node * 2 + 1,
            mid + 1,
            end,
            index,
            newValue
        );
    }

    tree[node] =
        tree[node * 2] +
        tree[node * 2 + 1];
}

// Range sum query
long long rangeSum(int node,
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

    long long leftSum = rangeSum(
        node * 2,
        start,
        mid,
        left,
        right
    );

    long long rightSum = rangeSum(
        node * 2 + 1,
        mid + 1,
        end,
        left,
        right
    );

    return leftSum + rightSum;
}

// Update a tree node's value
void updateNode(int node, long long newValue)
{
    value[node] = newValue;

    int index = tin[node];

    pointUpdate(
        1, 0, n - 1,
        index,
        newValue
    );
}

// Query subtree sum
long long querySubtree(int node)
{
    return rangeSum(
        1, 0, n - 1,
        tin[node],
        tout[node]
    );
}

// Display Euler Tour information
void displayEulerTour()
{
    cout << "\nEuler Tour Information:\n";

    cout << "Node\tTIN\tTOUT\tValue\n";

    for (int i = 1; i <= n; i++)
    {
        cout << i << "\t"
             << tin[i] << "\t"
             << tout[i] << "\t"
             << value[i] << endl;
    }

    cout << "\nFlattened Array:\n";

    for (int i = 0; i < n; i++)
    {
        cout << flat[i] << " ";
    }

    cout << endl;
}

// Display current node values
void displayValues()
{
    cout << "\nCurrent Node Values:\n";

    for (int i = 1; i <= n; i++)
    {
        cout << "Node " << i
             << " = " << value[i] << endl;
    }
}

int main()
{
    cout << "Enter number of nodes: ";
    cin >> n;

    if (n <= 0 || n >= MAX_SIZE)
    {
        cout << "Invalid number of nodes!" << endl;
        return 0;
    }

    initializeGraph();

    cout << "Enter values of all nodes:\n";

    for (int i = 1; i <= n; i++)
    {
        cout << "Node " << i << ": ";
        cin >> value[i];
    }

    cout << "\nEnter " << n - 1
         << " edges (u v):\n";

    for (int i = 0; i < n - 1; i++)
    {
        int u, v;

        cin >> u >> v;

        if (u < 1 || u > n ||
            v < 1 || v > n ||
            u == v)
        {
            cout << "Invalid edge!" << endl;
            return 0;
        }

        addEdge(u, v);
    }

    // Generate Euler Tour
    timer = 0;

    dfs(1, 0);

    // Build Segment Tree over flattened array
    build(1, 0, n - 1);

    cout << "\nEuler Tour generated successfully!\n";

    displayEulerTour();

    int q;

    cout << "\nEnter number of operations: ";
    cin >> q;

    if (q < 0)
    {
        cout << "Invalid number of operations!" << endl;
        return 0;
    }

    while (q--)
    {
        int type;

        cout << "\n1. Update Node Value";
        cout << "\n2. Query Subtree Sum";
        cout << "\n3. Display Euler Tour";
        cout << "\n4. Display Node Values";

        cout << "\nEnter operation: ";
        cin >> type;

        if (type == 1)
        {
            int node;
            long long newValue;

            cout << "Enter node and new value: ";
            cin >> node >> newValue;

            if (node < 1 || node > n)
            {
                cout << "Invalid node!" << endl;
                continue;
            }

            updateNode(node, newValue);

            cout << "Node value updated successfully."
                 << endl;
        }
        else if (type == 2)
        {
            int node;

            cout << "Enter node: ";
            cin >> node;

            if (node < 1 || node > n)
            {
                cout << "Invalid node!" << endl;
                continue;
            }

            cout << "Subtree sum of node "
                 << node << " = "
                 << querySubtree(node)
                 << endl;
        }
        else if (type == 3)
        {
            displayEulerTour();
        }
        else if (type == 4)
        {
            displayValues();
        }
        else
        {
            cout << "Invalid operation!" << endl;
        }
    }

    return 0;
}
