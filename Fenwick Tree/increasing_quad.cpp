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

    if (n < 4) {
        cout << "Increasing subsequences of length 4: 0\n";
        return 0;
    }

    sort(values.begin(), values.end());
    values.erase(unique(values.begin(), values.end()), values.end());

    int m = (int)values.size();
    vector<Fenwick> trees;
    for (int len = 0; len <= 4; ++len)
        trees.emplace_back(m);

    for (long long x : a) {
        int rank = lower_bound(values.begin(), values.end(), x) - values.begin() + 1;

        for (int len = 4; len >= 2; --len)
            trees[len].update(rank, trees[len - 1].query(rank - 1));

        trees[1].update(rank, 1);
    }

    cout << "Increasing subsequences of length 4: "
         << trees[4].query(m) << '\n';

    return 0;
}
