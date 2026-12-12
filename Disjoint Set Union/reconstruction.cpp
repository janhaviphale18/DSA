#include <iostream>
using namespace std;

const int MAX = 100;
const int MAX_EDGES = 1000;
const int MAX_NODES = 2 * MAX;

struct Edge {
    int u;
    int v;
    int weight;
};

struct DSU {
    int parent[MAX_NODES];
    int size[MAX_NODES];
    int nodeCount;

    void initialize(int n) {
        nodeCount = n;

        for (int i = 0; i < MAX_NODES; i++) {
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

    bool unite(int a, int b, int newNode) {
        int rootA = find(a);
        int rootB = find(b);

        if (rootA == rootB) {
            return false;
        }

        parent[rootA] = newNode;
        parent[rootB] = newNode;

        parent[newNode] = newNode;
        size[newNode] = size[rootA] + size[rootB];

        return true;
    }
};

int main() {
    DSU dsu;
    Edge edges[MAX_EDGES];

    int n, m;

    cout << "Enter number of original vertices (1-" << MAX << "): ";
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

    cout << "\nEnter each edge and its weight:\n";

    for (int i = 0; i < m; i++) {
        cout << "Edge " << i + 1 << " (u v weight): ";
        cin >> edges[i].u >> edges[i].v >> edges[i].weight;

        if (!cin ||
            edges[i].u < 1 || edges[i].u > n ||
            edges[i].v < 1 || edges[i].v > n) {
            cout << "Invalid edge.\n";
            return 1;
        }

        edges[i].u--;
        edges[i].v--;
    }

    // Sort edges by increasing weight.
    for (int i = 0; i < m - 1; i++) {
        for (int j = 0; j < m - i - 1; j++) {
            if (edges[j].weight > edges[j + 1].weight) {
                Edge temp = edges[j];
                edges[j] = edges[j + 1];
                edges[j + 1] = temp;
            }
        }
    }

    dsu.initialize(n);

    // A reconstruction tree needs at most 2*n - 1 nodes.
    int mergeNode = n;
    int treeParent[MAX_NODES];

    for (int i = 0; i < MAX_NODES; i++) {
        treeParent[i] = -1;
    }

    cout << "\n--- Kruskal Reconstruction Tree ---\n";

    for (int i = 0; i < m; i++) {
        int rootA = dsu.find(edges[i].u);
        int rootB = dsu.find(edges[i].v);

        if (rootA == rootB) {
            continue;
        }

        if (mergeNode >= 2 * n - 1) {
            cout << "Reconstruction tree capacity exceeded.\n";
            return 1;
        }

        int currentNode = mergeNode++;

        dsu.unite(rootA, rootB, currentNode);

        treeParent[rootA] = currentNode;
        treeParent[rootB] = currentNode;

        cout << "Created node " << currentNode + 1
             << " with merge weight " << edges[i].weight
             << " and component size " << dsu.size[currentNode]
             << '\n';
    }

    cout << "\nTotal reconstruction tree nodes: "
         << mergeNode << '\n';

    cout << "\nNode information:\n";

    for (int i = 0; i < mergeNode; i++) {
        cout << "Node " << i + 1;

        if (i < n) {
            cout << " (Original vertex)";
        } else {
            cout << " (Merge node)";
        }

        if (treeParent[i] == -1) {
            cout << " | Parent: None";
        } else {
            cout << " | Parent: " << treeParent[i] + 1;
        }

        cout << '\n';
    }

    cout << "\nFinal connected components: "
         << dsu.nodeCount << '\n';

    return 0;
}