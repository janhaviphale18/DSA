#include <iostream>
using namespace std;

const int MAX = 100;
const int MAX_EDGES = MAX * MAX;

struct Edge {
    int u;
    int v;
    int weight;
};

struct DisjointSet {
    int parent[MAX];
    int componentSize[MAX];

    void initialize(int n) {
        for (int i = 0; i < n; i++) {
            parent[i] = i;
            componentSize[i] = 1;
        }
    }

    int find(int element) {
        if (parent[element] != element) {
            parent[element] = find(parent[element]);
        }

        return parent[element];
    }

    bool unionSets(int a, int b) {
        int rootA = find(a);
        int rootB = find(b);

        if (rootA == rootB) {
            return false;
        }

        if (componentSize[rootA] < componentSize[rootB]) {
            parent[rootA] = rootB;
            componentSize[rootB] += componentSize[rootA];
        }
        else {
            parent[rootB] = rootA;
            componentSize[rootA] += componentSize[rootB];
        }

        return true;
    }
};

void sortEdges(Edge edges[], int m) {
    for (int i = 0; i < m - 1; i++) {
        for (int j = 0; j < m - i - 1; j++) {
            if (edges[j].weight > edges[j + 1].weight) {
                Edge temp = edges[j];
                edges[j] = edges[j + 1];
                edges[j + 1] = temp;
            }
        }
    }
}

int main() {
    Edge edges[MAX_EDGES];
    Edge mst[MAX - 1];

    DisjointSet ds;

    int n, m;
    int selectedEdges = 0;
    long long totalWeight = 0;

    cout << "DSU - BUILDING A MINIMUM SPANNING TREE\n";
    cout << "--------------------------------------\n";

    cout << "Enter the number of vertices (1-100): ";

    if (!(cin >> n) || n < 1 || n > MAX) {
        cout << "Invalid number of vertices!\n";
        return 1;
    }

    cout << "Enter the number of edges (0-10000): ";

    if (!(cin >> m) || m < 0 || m > MAX_EDGES) {
        cout << "Invalid number of edges!\n";
        return 1;
    }

    for (int i = 0; i < m; i++) {
        cout << "\nEnter edge " << i + 1
             << " (u v weight): ";

        if (!(cin >> edges[i].u
                  >> edges[i].v
                  >> edges[i].weight)) {
            cout << "Invalid input!\n";
            return 1;
        }

        if (edges[i].u < 1 || edges[i].u > n ||
            edges[i].v < 1 || edges[i].v > n) {
            cout << "Invalid vertices!\n";
            return 1;
        }
    }

    sortEdges(edges, m);
    ds.initialize(n);

    cout << "\nSorted Edges:\n";

    for (int i = 0; i < m; i++) {
        cout << edges[i].u << " - "
             << edges[i].v << " : "
             << edges[i].weight << endl;
    }

    cout << "\nBuilding Minimum Spanning Tree:\n";

    for (int i = 0; i < m && selectedEdges < n - 1; i++) {
        int u = edges[i].u - 1;
        int v = edges[i].v - 1;

        if (ds.unionSets(u, v)) {
            mst[selectedEdges] = edges[i];
            totalWeight += edges[i].weight;
            selectedEdges++;

            cout << "Added edge: "
                 << edges[i].u << " - "
                 << edges[i].v
                 << " | Weight: "
                 << edges[i].weight << endl;
        }
        else {
            cout << "Skipped edge: "
                 << edges[i].u << " - "
                 << edges[i].v
                 << " (Cycle detected)\n";
        }
    }

    cout << "\nFinal Minimum Spanning Tree:\n";

    if (n == 1) {
        cout << "Single vertex. No edges required.\n";
        cout << "MST Cost: 0\n";
    }
    else if (selectedEdges != n - 1) {
        cout << "MST cannot be constructed because the graph is disconnected.\n";
    }
    else {
        cout << "\nSelected MST Edges:\n";

        for (int i = 0; i < selectedEdges; i++) {
            cout << mst[i].u << " - "
                 << mst[i].v << " : "
                 << mst[i].weight << endl;
        }

        cout << "\nTotal Edges in MST: "
             << selectedEdges << endl;

        cout << "Minimum Spanning Tree Cost: "
             << totalWeight << endl;
    }

    return 0;
}
