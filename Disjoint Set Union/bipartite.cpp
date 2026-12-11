#include <iostream>
using namespace std;

const int MAX = 100;
const int MAX_EDGES = 10000;

struct Edge {
    int u;
    int v;
};

struct DSU {
    int parent[MAX];
    int size[MAX];

    void initialize(int n) {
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

        return true;
    }
};

int main() {
    int n, m;
    Edge edges[MAX_EDGES];
    DSU dsu;

    cout << "Enter number of vertices (1-" << MAX << "): ";
    cin >> n;

    if (!cin || n < 1 || n > MAX) {
        cout << "Invalid number of vertices.\n";
        return 1;
    }

    cout << "Enter number of edges (0-" << MAX_EDGES << "): ";
    cin >> m;

    if (!cin || m < 0 || m > MAX_EDGES) {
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

    dsu.initialize(n);

    bool bipartite = true;

    // Every edge must connect vertices in opposite partitions.
    for (int i = 0; i < m; i++) {
        int u = edges[i].u;
        int v = edges[i].v;

        if (!dsu.unite(u, v)) {
            bipartite = false;
            cout << "\nContradiction detected at edge "
                 << u + 1 << " - " << v + 1 << ".\n";
            break;
        }
    }

    if (bipartite) {
        cout << "\nGraph is bipartite.\n";
        cout << "No contradiction was detected.\n";
    } else {
        cout << "\nGraph is not bipartite.\n";
    }

    return 0;
}