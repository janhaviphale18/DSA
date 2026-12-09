#include <iostream>
using namespace std;

const int MAX = 100;

struct BasicDSU {
    int parent[MAX];
    int n;

    void initialize(int count) {
        n = count;

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int find(int element) {
        while (parent[element] != element) {
            element = parent[element];
        }

        return element;
    }

    bool unionSets(int a, int b) {
        int rootA = find(a);
        int rootB = find(b);

        if (rootA == rootB) {
            return false;
        }

        parent[rootB] = rootA;
        return true;
    }
};

struct OptimizedDSU {
    int parent[MAX];
    int size[MAX];
    int n;

    void initialize(int count) {
        n = count;

        for (int i = 0; i < n; i++) {
            parent[i] = i;
            size[i] = 1;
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

        if (size[rootA] < size[rootB]) {
            parent[rootA] = rootB;
            size[rootB] += size[rootA];
        }
        else {
            parent[rootB] = rootA;
            size[rootA] += size[rootB];
        }

        return true;
    }
};

void displayParent(int parent[], int n) {
    cout << "Element: ";
    for (int i = 0; i < n; i++) {
        cout << i + 1 << " ";
    }

    cout << "\nParent:  ";
    for (int i = 0; i < n; i++) {
        cout << parent[i] + 1 << " ";
    }

    cout << "\n";
}

int main() {
    BasicDSU basic;
    OptimizedDSU optimized;

    int n, operations, a, b;

    cout << "DSU - BASIC VS OPTIMIZED IMPLEMENTATION\n";
    cout << "----------------------------------------\n";

    cout << "Enter the number of elements (1-100): ";

    if (!(cin >> n) || n < 1 || n > MAX) {
        cout << "Invalid number of elements!\n";
        return 1;
    }

    basic.initialize(n);
    optimized.initialize(n);

    cout << "Enter the number of union operations: ";

    if (!(cin >> operations) || operations < 0 ||
        operations > 10000) {
        cout << "Invalid number of operations!\n";
        return 1;
    }

    for (int i = 0; i < operations; i++) {
        cout << "\nEnter two elements to merge: ";

        if (!(cin >> a >> b)) {
            cout << "Invalid input!\n";
            return 1;
        }

        if (a < 1 || a > n || b < 1 || b > n) {
            cout << "Invalid elements!\n";
            return 1;
        }

        basic.unionSets(a - 1, b - 1);
        optimized.unionSets(a - 1, b - 1);
    }

    cout << "\nBASIC DSU PARENT ARRAY:\n";
    displayParent(basic.parent, n);

    cout << "\nOPTIMIZED DSU PARENT ARRAY:\n";
    displayParent(optimized.parent, n);

    cout << "\nEnter an element to perform Find: ";

    if (!(cin >> a)) {
        cout << "Invalid input!\n";
        return 1;
    }

    if (a < 1 || a > n) {
        cout << "Invalid element!\n";
        return 1;
    }

    cout << "\nBasic DSU Representative: "
         << basic.find(a - 1) + 1 << endl;

    cout << "Optimized DSU Representative: "
         << optimized.find(a - 1) + 1 << endl;

    cout << "\nBasic DSU After Find:\n";
    displayParent(basic.parent, n);

    cout << "\nOptimized DSU After Find:\n";
    displayParent(optimized.parent, n);

    return 0;
}
