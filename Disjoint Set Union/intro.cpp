#include <iostream>
using namespace std;

const int MAX = 100;

struct DisjointSet {
    int elements[MAX];
    int n;

    void initialize(int count) {
        n = count;

        for (int i = 0; i < n; i++) {
            elements[i] = i + 1;
        }
    }

    void displaySets() {
        cout << "\nInitial Disjoint Sets:\n";

        for (int i = 0; i < n; i++) {
            cout << "Set " << i + 1
                 << " = {" << elements[i] << "}\n";
        }
    }

    void displayCount() {
        cout << "\nTotal number of disjoint sets: "
             << n << endl;
    }
};

int main() {
    DisjointSet ds;
    int n;

    cout << "DISJOINT SET UNION (DSU)\n";
    cout << "-----------------------\n";

    cout << "Enter the number of elements (1-100): ";

    if (!(cin >> n)) {
        cout << "Invalid input! Please enter an integer.\n";
        return 1;
    }

    if (n < 1 || n > MAX) {
        cout << "Invalid number of elements!\n";
        cout << "Please enter a value between 1 and 100.\n";
        return 1;
    }

    ds.initialize(n);
    ds.displaySets();
    ds.displayCount();

    return 0;
}
