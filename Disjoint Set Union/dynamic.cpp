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

    bool addEdge(int u, int v) {
        int rootU = find(u);
        int rootV = find(v);

        if (rootU == rootV) {
            return false;
        }

        if (componentSize[rootU] < componentSize[rootV]) {
            parent[rootU] = rootV;
            componentSize[rootV] += componentSize[rootU];
        }
        else {
            parent[rootV] = rootU;
            componentSize[rootU] += componentSize[rootV];
        }

        componentCount--;
        return true;
    }

    bool isConnected(int u, int v) {
        return find(u) == find(v);
    }

    void displayComponents() {
        cout << "\nCurrent Connected Components:\n";

        for (int i = 0; i < n; i++) {
            if (find(i) == i) {
                cout << "Component: ";

                for (int j = 0; j < n; j++) {
                    if (find(j) == i) {
                        cout << j + 1 << " ";
                    }
                }

                cout << "\n";
            }
        }

        cout << "Total Components: "
             << componentCount << endl;
    }

    void displayParentArray() {
        cout << "\nElement: ";
        for (int i = 0; i < n; i++) {
            cout << i + 1 << " ";
        }

        cout << "\nParent:  ";
        for (int i = 0; i < n; i++) {
            cout << parent[i] + 1 << " ";
        }

        cout << "\n";
    }
};

int main() {
    DisjointSet ds;
    int n, operations;
    int choice, u, v;

    cout << "DSU - DYNAMIC CONNECTIVITY WITH EDGE ADDITIONS\n";
    cout << "----------------------------------------------\n";

    cout << "Enter the number of vertices (1-100): ";

    if (!(cin >> n) || n < 1 || n > MAX) {
        cout << "Invalid number of vertices!\n";
        return 1;
    }

    ds.initialize(n);

    cout << "\nEnter the number of operations (0-10000): ";

    if (!(cin >> operations) || operations < 0 ||
        operations > 10000) {
        cout << "Invalid number of operations!\n";
        return 1;
    }

    for (int i = 0; i < operations; i++) {
        cout << "\nOperation " << i + 1 << "\n";
        cout << "1. Add edge\n";
        cout << "2. Check connectivity\n";
        cout << "3. Display components\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input!\n";
            return 1;
        }

        if (choice == 1) {
            cout << "Enter two vertices: ";

            if (!(cin >> u >> v)) {
                cout << "Invalid input!\n";
                return 1;
            }

            if (u < 1 || u > n || v < 1 || v > n) {
                cout << "Invalid vertices!\n";
                return 1;
            }

            if (ds.addEdge(u - 1, v - 1)) {
                cout << "Edge added successfully.\n";
            }
            else {
                cout << "Vertices already belong to the same component.\n";
                cout << "Adding this edge creates a cycle.\n";
            }

            ds.displayParentArray();
            ds.displayComponents();
        }
        else if (choice == 2) {
            cout << "Enter two vertices to check: ";

            if (!(cin >> u >> v)) {
                cout << "Invalid input!\n";
                return 1;
            }

            if (u < 1 || u > n || v < 1 || v > n) {
                cout << "Invalid vertices!\n";
                return 1;
            }

            if (ds.isConnected(u - 1, v - 1)) {
                cout << "Vertices are connected.\n";
            }
            else {
                cout << "Vertices are not connected.\n";
            }
        }
        else if (choice == 3) {
            ds.displayComponents();
        }
        else {
            cout << "Invalid choice!\n";
        }
    }

    cout << "\nFinal Connectivity State:\n";
    ds.displayParentArray();
    ds.displayComponents();

    return 0;
}
