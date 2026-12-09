#include <iostream>
using namespace std;

const int MAX = 100;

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
    Edge edges[MAX * MAX];
    Edge mst[MAX];

    DisjointSet ds;

    int n, m;
    int mstCount = 0;
    long long totalWeight = 0;

    cout << "DSU - KRUSKAL'S MINIMUM SPANNING TREE\n";
    cout << "-------------------------------------\n";

    cout << "Enter the number of vertices (1-100): ";

    if (!(cin >> n) || n < 1 || n > MAX) {
        cout << "Invalid number of vertices!\n";
        return 1;
    }

    cout << "Enter the number of edges (0-10000): ";

    if (!(cin >> m) || m < 0 || m > MAX * MAX) {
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

    cout << "\nEdges Sorted by Weight:\n";

    for (int i = 0; i < m; i++) {
        cout << edges[i].u << " - "
             << edges[i].v << " : "
             << edges[i].weight << endl;
    }

    cout << "\nSelecting MST Edges:\n";

    for (int i = 0; i < m && mstCount < n - 1; i++) {
        int u = edges[i].u - 1;
        int v = edges[i].v - 1;

        if (ds.unionSets(u, v)) {
            mst[mstCount] = edges[i];

            totalWeight += edges[i].weight;
            mstCount++;

            cout << "Selected: "
                 << edges[i].u << " - "
                 << edges[i].v
                 << " (Weight: "
                 << edges[i].weight << ")\n";
        }
        else {
            cout << "Rejected: "
                 << edges[i].u << " - "
                 << edges[i].v
                 << " (Would form a cycle)\n";
        }
    }

    cout << "\nMinimum Spanning Tree:\n";

    if (n == 1) {
        cout << "Single vertex. MST weight is 0.\n";
    }
    else if (mstCount != n - 1) {
        cout << "MST does not exist because the graph is disconnected.\n";
    }
    else {
        for (int i = 0; i < mstCount; i++) {
            cout << mst[i].u << " - "
                 << mst[i].v << " : "
                 << mst[i].weight << endl;
        }

        cout << "\nMinimum Spanning Tree Cost: "
             << totalWeight << endl;
    }

    return 0;
}
