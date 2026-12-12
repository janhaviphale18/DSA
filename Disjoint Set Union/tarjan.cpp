#include <iostream>
using namespace std;

const int MAX = 100;
const int MAX_EDGES = 2 * MAX;
const int MAX_QUERIES = 1000;

struct DSU {
    int parent[MAX];

    void initialize(int n) {
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }

        return parent[x];
    }

    void unite(int a, int b) {
        int rootA = find(a);
        int rootB = find(b);

        if (rootA != rootB) {
            parent[rootB] = rootA;
        }
    }
};

struct Graph {
    int head[MAX];
    int to[MAX_EDGES];
    int next[MAX_EDGES];
    int edgeCount;

    void initialize(int n) {
        edgeCount = 0;

        for (int i = 0; i < n; i++) {
            head[i] = -1;
        }
    }

    void addEdge(int u, int v) {
        to[edgeCount] = v;
        next[edgeCount] = head[u];
        head[u] = edgeCount++;
    }
};

struct QueryGraph {
    int head[MAX];
    int to[2 * MAX_QUERIES];
    int next[2 * MAX_QUERIES];
    int queryId[2 * MAX_QUERIES];
    int edgeCount;

    void initialize(int n) {
        edgeCount = 0;

        for (int i = 0; i < n; i++) {
            head[i] = -1;
        }
    }

    void addQuery(int u, int v, int id) {
        to[edgeCount] = v;
        queryId[edgeCount] = id;
        next[edgeCount] = head[u];
        head[u] = edgeCount++;
    }
};

struct TarjanLCA {
    DSU dsu;
    Graph tree;
    QueryGraph queries;

    int ancestor[MAX];
    bool visited[MAX];
    int answer[MAX_QUERIES];

    void initialize(int n) {
        dsu.initialize(n);
        tree.initialize(n);
        queries.initialize(n);

        for (int i = 0; i < n; i++) {
            ancestor[i] = i;
            visited[i] = false;
        }
    }

    void addTreeEdge(int u, int v) {
        tree.addEdge(u, v);
        tree.addEdge(v, u);
    }

    void addLCAQuery(int u, int v, int id) {
        queries.addQuery(u, v, id);
        queries.addQuery(v, u, id);
    }

    void dfs(int u, int parent) {
        visited[u] = true;
        ancestor[dsu.find(u)] = u;

        // Visit every child of the current vertex.
        for (int e = tree.head[u]; e != -1; e = tree.next[e]) {
            int v = tree.to[e];

            if (v == parent) {
                continue;
            }

            dfs(v, u);

            // Merge the child's completed subtree with u.
            dsu.unite(u, v);

            // The representative now represents the
            // combined subtree whose ancestor is u.
            ancestor[dsu.find(u)] = u;
        }

        // Answer queries whose other endpoint is visited.
        for (int e = queries.head[u]; e != -1;
             e = queries.next[e]) {

            int v = queries.to[e];
            int id = queries.queryId[e];

            if (visited[v]) {
                answer[id] = ancestor[dsu.find(v)];
            }
        }
    }

    void process(int root) {
        dfs(root, -1);
    }
};

int main() {
    TarjanLCA solver;

    int n, m;

    cout << "Enter number of vertices (1-" << MAX << "): ";
    cin >> n;

    if (!cin || n < 1 || n > MAX) {
        cout << "Invalid number of vertices.\n";
        return 1;
    }

    cout << "Enter number of edges (should be " << n - 1 << "): ";
    cin >> m;

    if (!cin || m != n - 1) {
        cout << "Invalid number of edges for a tree.\n";
        return 1;
    }

    solver.initialize(n);

    cout << "\nEnter tree edges:\n";

    for (int i = 0; i < m; i++) {
        int u, v;

        cout << "Edge " << i + 1 << ": ";
        cin >> u >> v;

        if (!cin || u < 1 || u > n ||
            v < 1 || v > n || u == v) {
            cout << "Invalid edge.\n";
            return 1;
        }

        solver.addTreeEdge(u - 1, v - 1);
    }

    int root;

    cout << "\nEnter root vertex: ";
    cin >> root;

    if (!cin || root < 1 || root > n) {
        cout << "Invalid root vertex.\n";
        return 1;
    }

    int q;

    cout << "Enter number of LCA queries (0-"
         << MAX_QUERIES << "): ";
    cin >> q;

    if (!cin || q < 0 || q > MAX_QUERIES) {
        cout << "Invalid number of queries.\n";
        return 1;
    }

    cout << "\nEnter query pairs:\n";

    for (int i = 0; i < q; i++) {
        int u, v;

        cout << "Query " << i + 1 << ": ";
        cin >> u >> v;

        if (!cin || u < 1 || u > n ||
            v < 1 || v > n) {
            cout << "Invalid query vertices.\n";
            return 1;
        }

        solver.addLCAQuery(u - 1, v - 1, i);
    }

    solver.process(root - 1);

    cout << "\n--- Tarjan Offline LCA Results ---\n";

    for (int i = 0; i < q; i++) {
        cout << "Query " << i + 1
             << ": Lowest Common Ancestor = "
             << solver.answer[i] + 1 << '\n';
    }

    return 0;
}