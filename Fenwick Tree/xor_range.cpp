#include <iostream>
#include <vector>
using namespace std;

struct Fenwick {
    int n;
    vector<long long> bit;

    Fenwick(int n) : n(n), bit(n + 1, 0) {}

    void update(int i, long long value) {
        while (i <= n) {
            bit[i] ^= value;
            i += i & -i;
        }
    }

    long long query(int i) const {
        long long result = 0;
        while (i > 0) {
            result ^= bit[i];
            i -= i & -i;
        }
        return result;
    }

    long long rangeQuery(int l, int r) const {
        return query(r) ^ query(l - 1);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cout << "Enter array size and number of operations: ";
    if (!(cin >> n >> q) || n < 1 || q < 0) {
        cout << "Invalid input.\n";
        return 1;
    }

    vector<long long> a(n + 1);
    Fenwick bit(n);

    cout << "Enter array elements: ";
    for (int i = 1; i <= n; ++i) {
        if (!(cin >> a[i])) {
            cout << "Invalid input.\n";
            return 1;
        }
        bit.update(i, a[i]);
    }

    cout << "Operations:\n";
    cout << "1 index value  (assign value)\n";
    cout << "2 left right   (range XOR query)\n";

    while (q--) {
        int type;
        if (!(cin >> type)) {
            cout << "Invalid operation.\n";
            return 1;
        }

        if (type == 1) {
            int index;
            long long value;

            if (!(cin >> index >> value) || index < 1 || index > n) {
                cout << "Invalid assignment.\n";
                return 1;
            }

            bit.update(index, a[index] ^ value);
            a[index] = value;
        }
        else if (type == 2) {
            int l, r;

            if (!(cin >> l >> r) || l < 1 || r > n || l > r) {
                cout << "Invalid range.\n";
                return 1;
            }

            cout << bit.rangeQuery(l, r) << '\n';
        }
        else {
            cout << "Unknown operation.\n";
            return 1;
        }
    }

    return 0;
}
