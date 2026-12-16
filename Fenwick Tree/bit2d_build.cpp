#include <iostream>
#include <vector>
using namespace std;

const int MAX_SIZE = 505;

long long matrix[MAX_SIZE][MAX_SIZE];
long long tree[MAX_SIZE][MAX_SIZE];

int n, m;

void update(int x, int y, long long value) {
    for (int i = x; i <= n; i += i & -i) {
        for (int j = y; j <= m; j += j & -j) {
            tree[i][j] += value;
        }
    }
}

long long prefixSum(int x, int y) {
    long long sum = 0;

    for (int i = x; i > 0; i -= i & -i) {
        for (int j = y; j > 0; j -= j & -j) {
            sum += tree[i][j];
        }
    }

    return sum;
}

long long rectangleSum(int x1, int y1, int x2, int y2) {
    return prefixSum(x2, y2)
         - prefixSum(x1 - 1, y2)
         - prefixSum(x2, y1 - 1)
         + prefixSum(x1 - 1, y1 - 1);
}

int main() {
    cout << "Enter matrix rows and columns: ";

    if (!(cin >> n >> m) || n <= 0 || m <= 0 ||
        n >= MAX_SIZE || m >= MAX_SIZE) {
        cout << "Invalid matrix dimensions.\n";
        return 0;
    }

    cout << "Enter matrix elements:\n";

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (!(cin >> matrix[i][j])) {
                cout << "Invalid input.\n";
                return 0;
            }

            update(i, j, matrix[i][j]);
        }
    }

    cout << "\n2D Fenwick Tree constructed successfully.\n";

    int q;

    cout << "Enter number of rectangle queries: ";

    if (!(cin >> q) || q < 0 || q > 100000) {
        cout << "Invalid query count.\n";
        return 0;
    }

    cout << "Enter each query as x1 y1 x2 y2:\n";

    for (int i = 0; i < q; i++) {
        int x1, y1, x2, y2;

        if (!(cin >> x1 >> y1 >> x2 >> y2) ||
            x1 < 1 || y1 < 1 || x2 > n || y2 > m ||
            x1 > x2 || y1 > y2) {
            cout << "Invalid rectangle.\n";
            return 0;
        }

        cout << "Query " << i + 1 << ": "
             << rectangleSum(x1, y1, x2, y2) << '\n';
    }

    return 0;
}