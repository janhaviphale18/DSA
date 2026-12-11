#include <iostream>
using namespace std;

const int MAX = 100;

struct DSU {
    int parent[MAX];
    int size[MAX];
    long long weight[MAX];
    int n;

    void initialize(int vertices) {
        n = vertices;

        for (int i = 0; i < n; i++) {
            parent[i] = i;
            size[i] = 1;
            weight[i] = 0;
        }
    }

    // weight[x] represents the difference between
    // x and its parent.
    int find(int x) {
        if (parent[x] == x) {
            return x;
        }

        int oldParent = parent[x];
        int root = find(oldParent);

        weight[x] += weight[oldParent];
        parent[x] = root;

        return root;
    }

    // Adds the constraint:
    // value[b] - value[a] = difference
    bool unite(int a, int b, long long difference) {
        int rootA = find(a);
        int rootB = find(b);

        long long weightA = weight[a];
        long long weightB = weight[b];

        if (rootA == rootB) {
            return (weightB - weightA) == difference;
        }

        if (size[rootA] >= size[rootB]) {
            parent[rootB] = rootA;

            weight[rootB] =
                difference + weightA - weightB;

            size[rootA] += size[rootB];
        } else {
            parent[rootA] = rootB;

            weight[rootA] =
                weightB - weightA - difference;

            size[rootB] += size[rootA];
        }

        return true;
    }

    bool getDifference(int a, int b, long long &answer) {
        int rootA = find(a);
        int rootB = find(b);

        if (rootA != rootB) {
            return false;
        }

        answer = weight[b] - weight[a];
        return true;
    }
};

int main() {
    DSU dsu;
    int n, operations;

    cout << "Enter number of vertices (1-" << MAX << "): ";
    cin >> n;

    if (!cin || n < 1 || n > MAX) {
        cout << "Invalid number of vertices.\n";
        return 1;
    }

    dsu.initialize(n);

    cout << "Enter number of weighted constraints: ";
    cin >> operations;

    if (!cin || operations < 0) {
        cout << "Invalid number of operations.\n";
        return 1;
    }

    bool consistent = true;

    for (int i = 0; i < operations; i++) {
        int a, b;
        long long difference;

        cout << "\nEnter vertices a and b: ";
        cin >> a >> b;

        if (!cin || a < 1 || a > n || b < 1 || b > n) {
            cout << "Invalid vertices.\n";
            return 1;
        }

        cout << "Enter value[b] - value[a]: ";
        cin >> difference;

        if (!cin) {
            cout << "Invalid difference.\n";
            return 1;
        }

        if (dsu.unite(a - 1, b - 1, difference)) {
            cout << "Constraint accepted.\n";
        } else {
            cout << "Contradiction detected!\n";
            consistent = false;
        }
    }

    cout << "\nConstraint system: "
         << (consistent ? "CONSISTENT" : "INCONSISTENT")
         << '\n';

    int queries;

    cout << "\nEnter number of difference queries: ";
    cin >> queries;

    if (!cin || queries < 0) {
        cout << "Invalid number of queries.\n";
        return 1;
    }

    for (int i = 0; i < queries; i++) {
        int a, b;
        long long answer;

        cout << "\nEnter vertices a and b: ";
        cin >> a >> b;

        if (!cin || a < 1 || a > n || b < 1 || b > n) {
            cout << "Invalid vertices.\n";
            return 1;
        }

        if (dsu.getDifference(a - 1, b - 1, answer)) {
            cout << "value[" << b << "] - value[" << a
                 << "] = " << answer << '\n';
        } else {
            cout << "Difference is unknown because vertices "
                 << "belong to different components.\n";
        }
    }

    return 0;
}