#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

const long long MOD = 1000000007LL;

struct Fenwick {
    int n;
    vector<long long> bit;

    Fenwick(int n) : n(n), bit(n + 1, 0) {}

    void update(int i, long long value) {
        while (i <= n) {
            bit[i] = (bit[i] + value) % MOD;
            i += i & -i;
        }
    }

    long long query(int i) const {
        long long result = 0;
        while (i > 0) {
            result = (result + bit[i]) % MOD;
            i -= i & -i;
        }
        return result;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cout << "Enter array size and subsequence length: ";
    if (!(cin >> n >> k) || n < 1 || k < 1) {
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

    if (k > n) {
        cout << "Decreasing subsequences: 0\n";
        return 0;
    }

    sort(values.begin(), values.end());
    values.erase(unique(values.begin(), values.end()), values.end());

    vector<Fenwick> trees;
    for (int len = 0; len <= k; ++len)
        trees.emplace_back((int)values.size());

    for (long long x : a) {
        int rank = lower_bound(values.begin(), values.end(), x) - values.begin() + 1;

        for (int len = k; len >= 2; --len) {
            long long total = trees[len - 1].query((int)values.size());
            long long notGreater = trees[len - 1].query(rank);
            long long ways = (total - notGreater + MOD) % MOD;
            trees[len].update(rank, ways);
        }

        trees[1].update(rank, 1);
    }

    cout << "Decreasing subsequences: "
         << trees[k].query((int)values.size()) << '\n';

    return 0;
}
