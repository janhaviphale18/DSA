#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Fenwick {
    int n;
    vector<long long> bit;

    Fenwick(int n) : n(n), bit(n + 1, 0) {}

    void update(int i, long long value) {
        while (i <= n) {
            bit[i] += value;
            i += i & -i;
        }
    }

    long long query(int i) const {
        long long result = 0;
        while (i > 0) {
            result += bit[i];
            i -= i & -i;
        }
        return result;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cout << "Enter array size: ";
    if (!(cin >> n) || n < 1) {
        cout << "Invalid input.\n";
        return 1;
    }

    vector<long long> a(n), values;
    cout << "Enter array elements: ";
    for (auto &x : a) {
        if (!(cin >> x)) {
            cout << "Invalid input.\n";
            return 1;
        }
        values.push_back(x);
    }

    sort(values.begin(), values.end());
    values.erase(unique(values.begin(), values.end()), values.end());

    Fenwick bit((int)values.size());
    long long inversions = 0;

    cout << "Inversion count for each prefix:\n";

    for (int i = 0; i < n; ++i) {
        int rank = lower_bound(values.begin(), values.end(), a[i]) - values.begin() + 1;

        inversions += i - bit.query(rank);
        bit.update(rank, 1);

        cout << inversions << (i + 1 == n ? '\n' : ' ');
    }

    return 0;
}
