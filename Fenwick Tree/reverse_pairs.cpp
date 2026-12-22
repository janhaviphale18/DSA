#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct BIT {
    int n;
    vector<long long> tree;

    BIT(int n) : n(n), tree(n + 1, 0) {}

    void update(int i) {
        for (; i <= n; i += i & -i)
            tree[i]++;
    }

    long long query(int i) {
        long long s = 0;
        for (; i > 0; i -= i & -i)
            s += tree[i];
        return s;
    }
};

int main() {
    int n;
    cin >> n;

    if (!cin || n <= 0 || n > 200000) return 0;

    vector<long long> a(n), values;

    for (auto& x : a) {
        cin >> x;
        if (!cin) return 0;
        values.push_back(x);
    }

    sort(values.begin(), values.end());
    values.erase(unique(values.begin(), values.end()), values.end());

    BIT bit((int)values.size());
    long long answer = 0;

    for (int i = n - 1; i >= 0; i--) {
        int low = 0;
        int high = (int)values.size();

        while (low < high) {
            int mid = low + (high - low) / 2;

            if ((__int128)2 * values[mid] < a[i])
                low = mid + 1;
            else
                high = mid;
        }

        answer += bit.query(low);

        int rank = lower_bound(
            values.begin(), values.end(), a[i]
        ) - values.begin() + 1;

        bit.update(rank);
    }

    cout << "Reverse pairs: " << answer << '\n';
    return 0;
}
