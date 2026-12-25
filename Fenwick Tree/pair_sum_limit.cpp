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
    long long limit;

    cout << "Enter array size and maximum pair sum: ";
    if (!(cin >> n >> limit) || n < 1) {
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
    long long answer = 0;

    for (long long x : a) {
        __int128 bound = (__int128)limit - x;

        int count = upper_bound(
            values.begin(), values.end(), bound,
            [](__int128 value, long long element) {
                return value < (__int128)element;
            }
        ) - values.begin();

        answer += bit.query(count);

        int rank = lower_bound(values.begin(), values.end(), x) - values.begin() + 1;
        bit.update(rank, 1);
    }

    cout << "Pairs with sum at most " << limit << ": " << answer << '\n';

    return 0;
}
