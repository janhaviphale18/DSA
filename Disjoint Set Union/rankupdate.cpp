#include <iostream>
using namespace std;

const int MAX = 100;

struct DisjointSet {
    int parent[MAX];
    int rank[MAX];
    int n;
    int componentCount;

    void initialize(int count) {
        n = count;
        componentCount = count;

        for (int i = 0; i < n; i++) {
            parent[i] = i;
            rank[i] = 0;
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
            cout << "Both elements already belong to the same set.\n";
            return false;
        }

        cout << "\nBefore Union:\n";
        cout << "Root A: " << rootA + 1
             << ", Rank: " << rank[rootA] << endl;
        cout << "Root B: " << rootB + 1
             << ", Rank: " << rank[rootB] << endl;

        if (rank[rootA] < rank[rootB]) {
            parent[rootA] = rootB;

            cout << "Root " << rootA + 1
                 << " attached below root " << rootB + 1 << ".\n";
        }
        else if (rank[rootA] > rank[rootB]) {
            parent[rootB] = rootA;

            cout << "Root " << rootB + 1
                 << " attached below root " << rootA + 1 << ".\n";
        }
        else {
            parent[rootB] = rootA;
            rank[rootA]++;

            cout << "Ranks are equal. Root " << rootB + 1
                 << " attached below root " << rootA + 1 << ".\n";

            cout << "Rank of root " << rootA + 1
                 << " increased to " << rank[rootA] << ".\n";
        }

        componentCount--;

        return true;
    }

    void displayArrays() {
        cout << "\nElement: ";
        for (int i = 0; i < n; i++) {
            cout << i + 1 << " ";
        }

        cout << "\nParent:  ";
        for (int i = 0; i < n; i++) {
            cout << parent[i] + 1 << " ";
        }

        cout << "\nRank:    ";
        for (int i = 0; i < n; i++) {
            cout << rank[i] << " ";
        }

        cout << "\n";
    }
};

int main() {
    DisjointSet ds;
    int n, operations, a, b;

    cout << "DSU - RANK UPDATES DURING UNION\n";
    cout << "-------------------------------\n";

    cout << "Enter the number of elements (1-100): ";

    if (!(cin >> n) || n < 1 || n > MAX) {
        cout << "Invalid number of elements!\n";
        return 1;
    }

    ds.initialize(n);

    cout << "\nInitial State:";
    ds.displayArrays();

    cout << "\nEnter the number of union operations: ";

    if (!(cin >> operations) || operations < 0 ||
        operations > 10000) {
        cout << "Invalid number of operations!\n";
        return 1;
    }

    for (int i = 0; i < operations; i++) {
        cout << "\nOperation " << i + 1 << endl;
        cout << "Enter two elements to merge: ";

        if (!(cin >> a >> b)) {
            cout << "Invalid input!\n";
            return 1;
        }

        if (a < 1 || a > n || b < 1 || b > n) {
            cout << "Invalid elements!\n";
            return 1;
        }

        ds.unionSets(a - 1, b - 1);

        cout << "\nAfter Union:";
        ds.displayArrays();
    }

    cout << "\nTotal Connected Components: "
         << ds.componentCount << endl;

    return 0;
}
