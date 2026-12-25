#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Operation {
    int type;
    int a;
    int b;
    long long value;
};

struct FenwickOfVectors {
    int n;
    vector<vector<long long>> coordinates;
    vector<vector<int>> bit;

    FenwickOfVectors(int n) : n(n), coordinates(n + 1), bit(n + 1) {}

    void prepare(int position, long long value) {
        for (int i = position; i <= n; i += i & -i)
            coordinates[i].push_back(value);
    }

    void build() {
        for (int i = 1; i <= n; ++i) {
            auto &v = coordinates[i];
            sort(v.begin(), v.end());
            v.erase(unique(v.begin(), v.end()), v.end());
            bit[i].assign(v.size() + 1, 0);
        }
    }

    void update(int position, long long value, int delta) {
        for (int i = position; i <= n; i += i & -i) {
            int index = lower_bound(
                coordinates[i].begin(), coordinates[i].end(), value
            ) - coordinates[i].begin() + 1;

            for (int j = index; j < (int)bit[i].size(); j += j & -j)
                bit[i][j] += delta;
        }
    }

    long long prefixQuery(int position, long long value) const {
        long long result = 0;

        for (int i = position; i > 0; i -= i & -i) {
            int index = upper_bound(
                coordinates[i].begin(), coordinates[i].end(), value
            ) - coordinates[i].begin();

            for (int j = index; j > 0; j -= j & -j)
                result += bit[i][j];
        }

        return result;
    }

    long long rangeQuery(int left, int right, long long value) const {
        return prefixQuery(right, value) - prefixQuery(left - 1, value);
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
    FenwickOfVectors bit(n);

    cout << "Enter array elements: ";
    for (int i = 1; i <= n; ++i) {
        if (!(cin >> a[i])) {
            cout << "Invalid input.\n";
            return 1;
        }
        bit.prepare(i, a[i]);
    }

    vector<Operation> operations(q);

    cout << "Operations:\n";
    cout << "1 position newValue  (point assignment)\n";
    cout << "2 left right value   (count elements <= value)\n";

    for (auto &op : operations) {
        if (!(cin >> op.type)) {
            cout << "Invalid operation.\n";
            return 1;
        }

        if (op.type == 1) {
            if (!(cin >> op.a >> op.value) || op.a < 1 || op.a > n) {
                cout << "Invalid assignment.\n";
                return 1;
            }
            bit.prepare(op.a, op.value);
        }
        else if (op.type == 2) {
            if (!(cin >> op.a >> op.b >> op.value) ||
                op.a < 1 || op.b > n || op.a > op.b) {
                cout << "Invalid range query.\n";
                return 1;
            }
        }
        else {
            cout << "Unknown operation.\n";
            return 1;
        }
    }

    bit.build();

    for (int i = 1; i <= n; ++i)
        bit.update(i, a[i], 1);

    for (const auto &op : operations) {
        if (op.type == 1) {
            bit.update(op.a, a[op.a], -1);
            a[op.a] = op.value;
            bit.update(op.a, a[op.a], 1);
        }
        else {
            cout << bit.rangeQuery(op.a, op.b, op.value) << '\n';
        }
    }

    return 0;
}
