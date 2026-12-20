#include <iostream>
#include <vector>
using namespace std;

struct BIT {
    int n;
    vector<long long> t;
    BIT(int n) : n(n), t(n + 1, 0) {}
    void add(int i, long long v) {
        for (; i <= n; i += i & -i) t[i] += v;
    }
    long long sum(int i) {
        long long s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
    int kth(long long k) {
        if (k <= 0 || k > sum(n)) return -1;
        int p = 0, step = 1;
        while (step * 2 <= n) step *= 2;
        for (; step; step /= 2) {
            int np = p + step;
            if (np <= n && t[np] < k) {
                p = np;
                k -= t[np];
            }
        }
        return p + 1;
    }
};

int main() {
    int limit, q;
    cin >> limit >> q;
    if (limit <= 0 || limit > 200000 || q < 0 || q > 200000) return 0;

    BIT bit(limit);

    cout << "Operations: 1 x (insert), 2 x (delete), 3 k (k-th smallest), 4 x (rank)\n";

    while (q--) {
        int type;
        long long x;
        cin >> type >> x;

        if (type == 1) {
            if (x >= 1 && x <= limit) bit.add((int)x, 1);
        } else if (type == 2) {
            if (x >= 1 && x <= limit && bit.sum((int)x) - bit.sum((int)x - 1) > 0)
                bit.add((int)x, -1);
        } else if (type == 3) {
            int pos = bit.kth(x);
            if (pos == -1) cout << "Invalid k\n";
            else cout << pos << '\n';
        } else if (type == 4) {
            if (x < 1) cout << "0\n";
            else if (x > limit) cout << bit.sum(limit) << '\n';
            else cout << bit.sum((int)x - 1) << '\n';
        } else {
            cout << "Invalid operation\n";
        }
    }
}
