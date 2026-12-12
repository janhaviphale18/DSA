#include <iostream>
using namespace std;

const int MAX = 100;
const int MAX_OPERATIONS = 1000;

struct Edge {
    int u;
    int v;
};

struct DSU {
    int parent[MAX];
    int size[MAX];
    int components;

    void initialize(int n) {
        components = n;

        for (int i = 0; i < n; i++) {
            parent[i] = i;
            size[i] = 1;
        }
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }

        return parent[x];
    }

    bool unite(int a, int b) {
        int rootA = find(a);
        int rootB = find(b);

        if (rootA == rootB) {
            return false;
        }

        if (size[rootA] < size[rootB]) {
            swap(rootA, rootB);
        }

        parent[rootB] = rootA;
        size[rootA] += size[rootB];
        components--;

        return true;
    }

    bool connected(int a, int b) {
        return find(a) == find(b);
    }
};

int main() {
    DSU dsu;

    Edge edges[MAX_OPERATIONS];
    int n, m;

    cout << "Enter number of vertices (1-" << MAX << "): ";
    cin >> n;

    if (!cin || n < 1 || n > MAX) {
        cout << "Invalid number of vertices.\n";
        return 1;
    }

    cout << "Enter number of edges (0-" << MAX_OPERATIONS << "): ";
    cin >> m;

    if (!cin || m < 0 || m > MAX_OPERATIONS) {
        cout << "Invalid number of edges.\n";
        return 1;
    }

    cout << "\nEnter the edges:\n";

    for (int i = 0; i < m; i++) {
        cout << "Edge " << i + 1 << ": ";
        cin >> edges[i].u >> edges[i].v;

        if (!cin ||
            edges[i].u < 1 || edges[i].u > n ||
            edges[i].v < 1 || edges[i].v > n) {
            cout << "Invalid edge.\n";
            return 1;
        }

        edges[i].u--;
        edges[i].v--;
    }

    // Initially, all edges are removed.
    dsu.initialize(n);

    int operations;

    cout << "\nEnter number of edge removals (0-" << m << "): ";
    cin >> operations;

    if (!cin || operations < 0 || operations > m) {
        cout << "Invalid number of removals.\n";
        return 1;
    }

    int removed[MAX_OPERATIONS] = {0};
    int removalOrder[MAX_OPERATIONS];

    cout << "Enter edge numbers to remove:\n";

    for (int i = 0; i < operations; i++) {
        int edgeNumber;

        cout << "Removal " << i + 1 << ": ";
        cin >> edgeNumber;

        if (!cin || edgeNumber < 1 || edgeNumber > m) {
            cout << "Invalid edge number.\n";
            return 1;
        }

        edgeNumber--;

        if (removed[edgeNumber]) {
            cout << "Edge has already been removed.\n";
            return 1;
        }

        removed[edgeNumber] = 1;
        removalOrder[i] = edgeNumber;
    }

    // Build the graph after all removals.
    for (int i = 0; i < m; i++) {
        if (!removed[i]) {
            dsu.unite(edges[i].u, edges[i].v);
        }
    }

    int answers[MAX_OPERATIONS];

    // Reverse the removals by restoring edges.
    for (int i = operations - 1; i >= 0; i--) {
        answers[i] = dsu.components;

        int edgeIndex = removalOrder[i];

        dsu.unite(
            edges[edgeIndex].u,
            edges[edgeIndex].v
        );
    }

    cout << "\n--- Reverse Processing Results ---\n";

    for (int i = 0; i < operations; i++) {
        cout << "After removal of edge "
             << removalOrder[i] + 1
             << ", connected components = "
             << answers[i] << '\n';
    }

    cout << "\nInitial graph components = "
         << dsu.components << '\n';

    return 0;
}