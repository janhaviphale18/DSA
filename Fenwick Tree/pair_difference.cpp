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
    long long low, high;

    cout << "Enter array size and difference range: ";
    if (!(cin >> n >> low >> high) || n < 1 || low > high) {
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
        __int128 minimum = (__int128)x - high;
        __int128 maximum = (__int128)x - low;

        int leftCount = lower_bound(
            values.begin(), values.end(), minimum,
            [] (long long element, __int128 value) {
                return (__int128)element < value;
            }
        ) - values.begin();

        int rightCount = upper_bound(
            values.begin(), values.end(), maximum,
            [] ( __int128 value, long long element) {
                return value < (__int128)element;
            }
        ) - values.begin();

        answer += bit.query(rightCount) - bit.query(leftCount);

        int rank = lower_bound(values.begin(), values.end(), x) - values.begin() + 1;
        bit.update(rank, 1);
    }

    cout << "Pairs satisfying low <= a[j] - a[i] <= high: "
         << answer << '\n';

    return 0;
}
