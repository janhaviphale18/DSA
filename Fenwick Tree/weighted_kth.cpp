#include <iostream>
#include <vector>
using namespace std;

struct BIT {
    int n;
    vector<long long> tree;

    BIT(int n) : n(n), tree(n + 1, 0) {}

    void update(int i, long long value) {
        for (; i <= n; i += i & -i)
            tree[i] += value;
    }

    long long sum(int i) {
        long long s = 0;
        for (; i > 0; i -= i & -i)
            s += tree[i];
        return s;
    }

    int kth(long long k) {
        if (k <= 0 || k > sum(n)) return -1;

        int pos = 0;
        int step = 1;

        while (step <= n / 2) step *= 2;

        for (; step > 0; step /= 2) {
            int next = pos + step;

            if (next <= n && tree[next] < k) {
                pos = next;
                k -= tree[next];
            }
        }

        return pos + 1;
    }
};

int main() {
    int n, q;
    cin >> n >> q;

    if (!cin || n <= 0 || n > 200000 ||
        q < 0 || q > 200000) return 0;

    BIT bit(n);

    cout << "Enter initial non-negative weights:\n";

    for (int i = 1; i <= n; i++) {
        long long weight;
        cin >> weight;

        if (!cin || weight < 0) return 0;

        bit.update(i, weight);
    }

    cout << "Operations:\n";
    cout << "1 index value - Add weight\n";
    cout << "2 k - Find the index containing weighted rank k\n";
    cout << "3 left right - Find total weight in a range\n";

    while (q--) {
        int type;
        cin >> type;

        if (!cin) return 0;

        if (type == 1) {
            int index;
            long long value;
            cin >> index >> value;

            if (!cin || index < 1 || index > n || value < 0)
                return 0;

            bit.update(index, value);
        }
        else if (type == 2) {
            long long k;
            cin >> k;

            if (!cin) return 0;

            int answer = bit.kth(k);

            if (answer == -1)
                cout << "Invalid weighted rank\n";
            else
                cout << "Index: " << answer << '\n';
        }
        else if (type == 3) {
            int left, right;
            cin >> left >> right;

            if (!cin || left < 1 || right > n || left > right)
                return 0;

            cout << bit.sum(right) - bit.sum(left - 1) << '\n';
        }
        else {
            cout << "Invalid operation\n";
            return 0;
        }
    }

    return 0;
}
