#include <iostream>
using namespace std;

const int MAX = 100;

struct DisjointSet {
    int parent[MAX];
    int componentSize[MAX];
    int n;
    int componentCount;

    void initialize(int count) {
        n = count;
        componentCount = count;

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

        componentCount--;
        return true;
    }
};

int main() {
    DisjointSet ds;

    int n, edges, u, v;
    int redundantCount = 0;

    int redundantU[MAX];
    int redundantV[MAX];

    cout << "DSU - DETECTING REDUNDANT CONNECTIONS\n";
    cout << "-------------------------------------\n";

    cout << "Enter the number of vertices (1-100): ";

    if (!(cin >> n) || n < 1 || n > MAX) {
        cout << "Invalid number of vertices!\n";
        return 1;
    }

    ds.initialize(n);

    cout << "Enter the number of edges (0-10000): ";

    if (!(cin >> edges) || edges < 0 || edges > 10000) {
        cout << "Invalid number of edges!\n";
        return 1;
    }

    for (int i = 0; i < edges; i++) {
        cout << "\nEnter edge " << i + 1 << " (u v): ";

        if (!(cin >> u >> v)) {
            cout << "Invalid input!\n";
            return 1;
        }

        if (u < 1 || u > n || v < 1 || v > n) {
            cout << "Invalid vertices!\n";
            return 1;
        }

        if (!ds.unionSets(u - 1, v - 1)) {
            cout << "Redundant connection detected: ("
                 << u << ", " << v << ")\n";

            redundantU[redundantCount] = u;
            redundantV[redundantCount] = v;
            redundantCount++;
        }
        else {
            cout << "Connection added successfully.\n";
        }
    }

    cout << "\nRedundant Connections:\n";

    if (redundantCount == 0) {
        cout << "No redundant connections found.\n";
    }
    else {
        for (int i = 0; i < redundantCount; i++) {
            cout << "(" << redundantU[i]
                 << ", " << redundantV[i] << ")\n";
        }
    }

    cout << "\nTotal Redundant Connections: "
         << redundantCount << endl;

    cout << "Total Connected Components: "
         << ds.componentCount << endl;

    return 0;
}
