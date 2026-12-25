#include <iostream>
#include <vector>
using namespace std;

struct Fenwick {
    int n;
    vector<int> bit;

    Fenwick(int n) : n(n), bit(n + 1, 0) {}

    void update(int i, int value) {
        while (i <= n) {
            bit[i] += value;
            i += i & -i;
        }
    }

    int kth(int k) const {
        int pos = 0;
        int step = 1;

        while (step * 2 <= n)
            step *= 2;

        for (; step > 0; step /= 2) {
            int next = pos + step;
            if (next <= n && bit[next] < k) {
                pos = next;
                k -= bit[next];
            }
        }

        return pos + 1;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    unsigned long long rank;

    cout << "Enter n and 1-based permutation rank: ";
    if (!(cin >> n >> rank) || n < 1 || n > 20 || rank < 1) {
        cout << "Invalid input. n must be between 1 and 20.\n";
        return 1;
    }

    vector<unsigned long long> fact(n + 1, 1);
    for (int i = 1; i <= n; ++i)
        fact[i] = fact[i - 1] * i;

    if (rank > fact[n]) {
        cout << "Rank exceeds the total number of permutations.\n";
        return 1;
    }

    Fenwick bit(n);
    for (int i = 1; i <= n; ++i)
        bit.update(i, 1);

    cout << "Permutation: ";

    for (int remaining = n; remaining >= 1; --remaining) {
        unsigned long long block = fact[remaining - 1];
        unsigned long long index = (rank - 1) / block + 1;

        int value = bit.kth((int)index);
        cout << value << (remaining == 1 ? '\n' : ' ');

        bit.update(value, -1);
        rank = (rank - 1) % block + 1;
    }

    return 0;
}
