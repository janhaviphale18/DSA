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
    DisjointSet ds;

    int n, m;
    long long totalCost = 0;
    int selectedEdges = 0;

    cout << "DSU - FINDING MINIMUM SPANNING TREE COST\n";
    cout << "----------------------------------------\n";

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

    cout << "\nProcessing edges using Kruskal's algorithm:\n";

    for (int i = 0; i < m && selectedEdges < n - 1; i++) {
        int u = edges[i].u - 1;
        int v = edges[i].v - 1;

        if (ds.unionSets(u, v)) {
            totalCost += edges[i].weight;
            selectedEdges++;

            cout << "Selected edge: "
                 << edges[i].u << " - "
                 << edges[i].v
                 << " | Weight: "
                 << edges[i].weight << endl;
        }
    }

    cout << "\nMinimum Spanning Tree Result:\n";

    if (n == 1) {
        cout << "Minimum Spanning Tree Cost: 0\n";
    }
    else if (selectedEdges != n - 1) {
        cout << "MST does not exist. Graph is disconnected.\n";
    }
    else {
        cout << "Number of selected edges: "
             << selectedEdges << endl;

        cout << "Minimum Spanning Tree Cost: "
             << totalCost << endl;
    }

    return 0;
}
