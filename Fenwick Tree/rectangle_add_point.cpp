#include <iostream>
#include <vector>
using namespace std;

struct Fenwick2D {
    int n, m;
    vector<vector<long long>> bit;

    Fenwick2D(int n, int m) : n(n), m(m),
        bit(n + 1, vector<long long>(m + 1, 0)) {}

    void update(int x, int y, long long value) {
        for (int i = x; i <= n; i += i & -i)
            for (int j = y; j <= m; j += j & -j)
                bit[i][j] += value;
    }

    long long query(int x, int y) const {
        long long result = 0;
        for (int i = x; i > 0; i -= i & -i)
            for (int j = y; j > 0; j -= j & -j)
                result += bit[i][j];
        return result;
    }

    void rectangleAdd(int x1, int y1, int x2, int y2, long long value) {
        update(x1, y1, value);
        if (y2 < m) update(x1, y2 + 1, -value);
        if (x2 < n) update(x2 + 1, y1, -value);
        if (x2 < n && y2 < m) update(x2 + 1, y2 + 1, value);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cout << "Enter rows, columns and number of operations: ";
    if (!(cin >> n >> m >> q) || n < 1 || m < 1 || q < 0) {
        cout << "Invalid input.\n";
        return 1;
    }

    Fenwick2D bit(n, m);

    cout << "Operations:\n";
    cout << "1 x1 y1 x2 y2 value  (rectangle addition)\n";
    cout << "2 x y                (point query)\n";

    while (q--) {
        int type;
        if (!(cin >> type)) {
            cout << "Invalid operation.\n";
            return 1;
        }

        if (type == 1) {
            int x1, y1, x2, y2;
            long long value;

            if (!(cin >> x1 >> y1 >> x2 >> y2 >> value) ||
                x1 < 1 || y1 < 1 || x2 > n || y2 > m ||
                x1 > x2 || y1 > y2) {
                cout << "Invalid rectangle update.\n";
                return 1;
            }

            bit.rectangleAdd(x1, y1, x2, y2, value);
        }
        else if (type == 2) {
            int x, y;

            if (!(cin >> x >> y) || x < 1 || x > n || y < 1 || y > m) {
                cout << "Invalid point query.\n";
                return 1;
            }

            cout << bit.query(x, y) << '\n';
        }
        else {
            cout << "Unknown operation.\n";
            return 1;
        }
    }

    return 0;
}
